/**
* @file     Font.cpp
* @brief    文字テクスチャの生成・管理
*/

//＝＝＝インクルード＝＝＝
#include "Font.h"
#include <vector>
#include <cstring>

// Windows標準GDI
#pragma comment(lib, "gdi32.lib")

//==================================================
// コンストラクタ
//==================================================
Font::Font()
    : m_hDC(nullptr)
    , m_hFont(nullptr)
    , m_hOldFont(nullptr)
{
}

//==================================================
// デストラクタ
//==================================================
Font::~Font()
{
    Uninit();
}

//==================================================
// 初期化
//==================================================
bool Font::Init(int fontSize)
{
    Uninit();

    if (fontSize <= 0)
        return false;

    // 描画用DC生成
    m_hDC = CreateCompatibleDC(nullptr);

    if (!m_hDC)
        return false;

    // フォント生成
    m_hFont = CreateFontW(
        -fontSize,
        0,
        0,
        0,
        FW_NORMAL,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        L"Segoe UI"
    );

    if (!m_hFont)
    {
        Uninit();
        return false;
    }

    m_hOldFont = SelectObject(
        m_hDC,
        m_hFont
    );

    if (!m_hOldFont ||
        m_hOldFont == HGDI_ERROR)
    {
        m_hOldFont = nullptr;
        Uninit();
        return false;
    }

    SetTextColor(
        m_hDC,
        RGB(255, 255, 255)
    );

    SetBkMode(m_hDC, TRANSPARENT);

    return true;
}

//==================================================
// 終了処理
//==================================================
void Font::Uninit()
{
    // テクスチャ解放
    m_cache.clear();

    // 元のフォントに戻す
    if (m_hDC && m_hOldFont)
    {
        SelectObject(m_hDC, m_hOldFont);
        m_hOldFont = nullptr;
    }

    // フォント解放
    if (m_hFont)
    {
        DeleteObject(m_hFont);
        m_hFont = nullptr;
    }

    // DC解放
    if (m_hDC)
    {
        DeleteDC(m_hDC);
        m_hDC = nullptr;
    }
}

//==================================================
// 文字テクスチャ取得
//==================================================
Texture* Font::GetTexture(
    const std::wstring& text)
{
    if (text.empty() || !m_hDC)
        return nullptr;

    // 生成済みなら再利用
    auto it = m_cache.find(text);

    if (it != m_cache.end())
    {
        return it->second.get();
    }

    // キャッシュの増えすぎを防止
    if (m_cache.size() >= 256)
    {
        m_cache.clear();
    }

    // 新規生成
    auto texture = CreateTexture(text);

    if (!texture)
        return nullptr;

    Texture* result = texture.get();

    m_cache.emplace(
        text,
        std::move(texture)
    );

    return result;
}

//==================================================
// 文字テクスチャ生成
//==================================================
std::unique_ptr<Texture> Font::CreateTexture(
    const std::wstring& text)
{
    if (!m_hDC || text.empty())
        return nullptr;

    // 長すぎる文字列を制限
    if (text.size() > 256)
        return nullptr;

    int length = static_cast<int>(
        text.size()
        );

    // 文字列のサイズ取得
    SIZE textSize{};

    if (!GetTextExtentPoint32W(
        m_hDC,
        text.c_str(),
        length,
        &textSize))
    {
        return nullptr;
    }

    // 文字の周囲に余白を追加
    int width = textSize.cx + 4;
    int height = textSize.cy + 4;

    if (width <= 0 || height <= 0)
        return nullptr;

    // ビットマップ情報
    BITMAPINFO bmi{};

    bmi.bmiHeader.biSize =
        sizeof(BITMAPINFOHEADER);

    bmi.bmiHeader.biWidth = width;

    // 負数で左上原点にする
    bmi.bmiHeader.biHeight = -height;

    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits = nullptr;

    // ビットマップ生成
    HBITMAP hBitmap = CreateDIBSection(
        m_hDC,
        &bmi,
        DIB_RGB_COLORS,
        &pBits,
        nullptr,
        0
    );

    if (!hBitmap || !pBits)
    {
        if (hBitmap)
            DeleteObject(hBitmap);

        return nullptr;
    }

    HGDIOBJ hOldBitmap =
        SelectObject(m_hDC, hBitmap);

    if (!hOldBitmap ||
        hOldBitmap == HGDI_ERROR)
    {
        DeleteObject(hBitmap);
        return nullptr;
    }

    size_t pixelCount =
        static_cast<size_t>(width) * height;

    // 背景を黒色で初期化
    std::memset(
        pBits,
        0,
        pixelCount * 4
    );

    // 文字描画
    BOOL result = TextOutW(
        m_hDC,
        2,
        2,
        text.c_str(),
        length
    );

    // GDI描画完了待ち
    GdiFlush();

    if (!result)
    {
        SelectObject(m_hDC, hOldBitmap);
        DeleteObject(hBitmap);

        return nullptr;
    }

    // RGBAテクスチャ用データ
    std::vector<unsigned char> pixels(
        pixelCount * 4
    );

    const unsigned char* src =
        static_cast<const unsigned char*>(
            pBits
            );

    // 文字の明るさを透明度に変換
    for (size_t i = 0; i < pixelCount; ++i)
    {
        size_t index = i * 4;

        unsigned char alpha =
            src[index];

        pixels[index + 0] = 255;
        pixels[index + 1] = 255;
        pixels[index + 2] = 255;
        pixels[index + 3] = alpha;
    }

    // GDIビットマップ解放
    SelectObject(m_hDC, hOldBitmap);
    DeleteObject(hBitmap);

    // DirectXテクスチャ生成
    auto texture =
        std::make_unique<Texture>();

    HRESULT hr = texture->Create(
        DXGI_FORMAT_R8G8B8A8_UNORM,
        static_cast<UINT>(width),
        static_cast<UINT>(height),
        pixels.data()
    );

    if (FAILED(hr))
        return nullptr;

    return texture;
}