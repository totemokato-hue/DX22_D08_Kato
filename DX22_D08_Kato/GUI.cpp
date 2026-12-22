/**
* @file     GUI.cpp
* @brief    GUIの基本機能
*/

//＝＝＝インクルード＝＝＝
#include "GUI.h"
#include "Sprite.h"
#include "DirectX.h"

//＝＝＝定数＝＝＝
namespace
{
    constexpr float GUI_WIDTH = 1280.0f;
    constexpr float GUI_HEIGHT = 720.0f;
}

//==================================================
// コンストラクタ
//==================================================
GUI::GUI()
    : m_pWhiteTexture(nullptr)
    , m_pBlendState(nullptr)
    , m_pOldBlendState(nullptr)
    , m_oldBlendFactor{}
    , m_oldSampleMask(0xffffffff)
    , m_mousePos{}
    , m_mouseDown(false)
    , m_oldMouseDown(false)
    , m_mouseTrigger(false)
    , m_mouseValid(false)
{
}

//==================================================
// デストラクタ
//==================================================
GUI::~GUI()
{
    // フォント解放
    m_font.Uninit();

    // 白色テクスチャ解放
    delete m_pWhiteTexture;
    m_pWhiteTexture = nullptr;

    // ブレンドステート解放
    if (m_pBlendState)
    {
        m_pBlendState->Release();
        m_pBlendState = nullptr;
    }

    if (m_pOldBlendState)
    {
        m_pOldBlendState->Release();
        m_pOldBlendState = nullptr;
    }
}

//==================================================
// 初期化
//==================================================
bool GUI::Init()
{
    if (m_pWhiteTexture && m_pBlendState)
        return true;

    // 白色テクスチャ生成
    m_pWhiteTexture = new Texture();

    unsigned char pixel[4] =
    {
        255, 255, 255, 255
    };

    HRESULT hr = m_pWhiteTexture->Create(
        DXGI_FORMAT_R8G8B8A8_UNORM,
        1,
        1,
        pixel
    );

    if (FAILED(hr))
    {
        delete m_pWhiteTexture;
        m_pWhiteTexture = nullptr;

        return false;
    }

    // フォント初期化
    if (!m_font.Init(18))
    {
        delete m_pWhiteTexture;
        m_pWhiteTexture = nullptr;

        return false;
    }

    // アルファブレンド設定
    D3D11_BLEND_DESC desc{};

    desc.AlphaToCoverageEnable = FALSE;
    desc.IndependentBlendEnable = FALSE;

    desc.RenderTarget[0].BlendEnable = TRUE;

    desc.RenderTarget[0].SrcBlend =
        D3D11_BLEND_SRC_ALPHA;

    desc.RenderTarget[0].DestBlend =
        D3D11_BLEND_INV_SRC_ALPHA;

    desc.RenderTarget[0].BlendOp =
        D3D11_BLEND_OP_ADD;

    desc.RenderTarget[0].SrcBlendAlpha =
        D3D11_BLEND_ONE;

    desc.RenderTarget[0].DestBlendAlpha =
        D3D11_BLEND_INV_SRC_ALPHA;

    desc.RenderTarget[0].BlendOpAlpha =
        D3D11_BLEND_OP_ADD;

    desc.RenderTarget[0].RenderTargetWriteMask =
        D3D11_COLOR_WRITE_ENABLE_ALL;

    // ブレンドステート生成
    hr = GetDevice()->CreateBlendState(
        &desc,
        &m_pBlendState
    );

    if (FAILED(hr))
    {
        m_font.Uninit();

        delete m_pWhiteTexture;
        m_pWhiteTexture = nullptr;

        return false;
    }

    // 初期化時の誤クリック防止
    m_oldMouseDown =
        (GetAsyncKeyState(VK_LBUTTON)
            & 0x8000) != 0;

    return true;
}

//==================================================
// マウス更新
//==================================================
void GUI::Update()
{
    m_mouseDown =
        (GetAsyncKeyState(VK_LBUTTON)
            & 0x8000) != 0;

    m_mouseTrigger =
        m_mouseDown && !m_oldMouseDown;

    m_oldMouseDown = m_mouseDown;

    m_mouseValid = false;

    if (!GetSwapChain())
        return;

    // ウィンドウハンドル取得
    DXGI_SWAP_CHAIN_DESC desc{};

    if (FAILED(
        GetSwapChain()->GetDesc(&desc)))
    {
        return;
    }

    HWND hWnd = desc.OutputWindow;

    // 非アクティブ時は無効
    if (GetForegroundWindow() != hWnd)
        return;

    // マウス座標取得
    POINT mouse{};

    if (!GetCursorPos(&mouse))
        return;

    // クライアント座標に変換
    if (!ScreenToClient(hWnd, &mouse))
        return;

    RECT client{};

    if (!GetClientRect(hWnd, &client))
        return;

    float width =
        static_cast<float>(
            client.right - client.left
            );

    float height =
        static_cast<float>(
            client.bottom - client.top
            );

    if (width <= 0.0f || height <= 0.0f)
        return;

    // ウィンドウ外なら無効
    if (mouse.x < 0 ||
        mouse.x >= width ||
        mouse.y < 0 ||
        mouse.y >= height)
    {
        return;
    }

    // GUI座標に変換
    m_mousePos.x =
        static_cast<float>(mouse.x)
        / width * GUI_WIDTH;

    m_mousePos.y =
        static_cast<float>(mouse.y)
        / height * GUI_HEIGHT;

    m_mouseValid = true;
}

//==================================================
// GUI描画開始
//==================================================
void GUI::BeginDraw()
{
    using namespace DirectX;

    // 深度テスト無効
    SetDepthTest(DEPTH_DISABLE);

    // 現在のブレンドステートを保存
    GetContext()->OMGetBlendState(
        &m_pOldBlendState,
        m_oldBlendFactor,
        &m_oldSampleMask
    );

    // GUI用ブレンドステート
    float blendFactor[4] =
    {
        0.0f, 0.0f, 0.0f, 0.0f
    };

    GetContext()->OMSetBlendState(
        m_pBlendState,
        blendFactor,
        0xffffffff
    );

    // 標準Spriteシェーダーを使用
    Sprite::SetVertexShader(nullptr);
    Sprite::SetPixelShader(nullptr);

    XMFLOAT4X4 world;
    XMFLOAT4X4 view;
    XMFLOAT4X4 projection;

    XMStoreFloat4x4(
        &world,
        XMMatrixIdentity()
    );

    XMStoreFloat4x4(
        &view,
        XMMatrixIdentity()
    );

    // 既存Spriteと同じ座標系
    // 裏面カリング対策
    XMStoreFloat4x4(
        &projection,
        XMMatrixTranspose(
            XMMatrixOrthographicOffCenterLH(
                0.0f,
                GUI_WIDTH,
                0.0f,
                GUI_HEIGHT,
                0.0f,
                1.0f
            )
        )
    );

    Sprite::SetWorld(world);
    Sprite::SetView(view);
    Sprite::SetProjection(projection);

    Sprite::SetUVPos(
        { 0.0f, 0.0f }
    );

    Sprite::SetUVScale(
        { 1.0f, 1.0f }
    );
}

//==================================================
// GUI描画終了
//==================================================
void GUI::EndDraw()
{
    // Spriteの色を戻す
    Sprite::SetColor(
        { 1.0f, 1.0f, 1.0f, 1.0f }
    );

    Sprite::SetTexture(nullptr);

    // 元のブレンドステートに戻す
    GetContext()->OMSetBlendState(
        m_pOldBlendState,
        m_oldBlendFactor,
        m_oldSampleMask
    );

    if (m_pOldBlendState)
    {
        m_pOldBlendState->Release();
        m_pOldBlendState = nullptr;
    }

    // 深度テスト有効
    SetDepthTest(DEPTH_ENABLE);
}

//==================================================
// テクスチャ描画
//==================================================
void GUI::DrawTexture(
    Texture* texture,
    const GUIRect& rect,
    const DirectX::XMFLOAT4& color)
{
    if (!texture)
        return;

    if (rect.width <= 0.0f ||
        rect.height <= 0.0f)
    {
        return;
    }

    Sprite::SetTexture(texture);

    // 左上原点からSprite座標に変換
    Sprite::SetOffset(
        {
            rect.x + rect.width * 0.5f,

            GUI_HEIGHT -
                (rect.y + rect.height * 0.5f)
        }
    );

    Sprite::SetSize(
        {
            rect.width,
            rect.height
        }
    );

    Sprite::SetUVPos(
        { 0.0f, 0.0f }
    );

    Sprite::SetUVScale(
        { 1.0f, 1.0f }
    );

    Sprite::SetColor(color);

    Sprite::Draw();
}

//==================================================
// 四角形描画
//==================================================
void GUI::DrawRect(
    const GUIRect& rect,
    const DirectX::XMFLOAT4& color)
{
    DrawTexture(
        m_pWhiteTexture,
        rect,
        color
    );
}

//==================================================
// ボタン描画
//==================================================
void GUI::DrawButton(
    const GUIRect& rect,
    bool selected)
{
    DirectX::XMFLOAT4 color;

    // 選択状態
    if (selected)
    {
        color =
        {
            0.20f, 0.42f, 0.65f, 1.0f
        };
    }
    else
    {
        color =
        {
            0.28f, 0.30f, 0.34f, 1.0f
        };
    }

    // マウスが重なっている
    if (IsHover(rect))
    {
        color =
        {
            0.38f, 0.52f, 0.65f, 1.0f
        };

        // 押している
        if (m_mouseDown)
        {
            color =
            {
                0.15f, 0.30f, 0.48f, 1.0f
            };
        }
    }

    // 外枠
    DrawRect(
        rect,
        { 0.10f, 0.11f, 0.13f, 1.0f }
    );

    // 内側
    DrawRect(
        {
            rect.x + 1.0f,
            rect.y + 1.0f,
            rect.width - 2.0f,
            rect.height - 2.0f
        },
        color
    );
}

//==================================================
// 文字付きボタン描画
//==================================================
void GUI::DrawButton(
    const GUIRect& rect,
    const wchar_t* text,
    bool selected)
{
    // ボタン背景
    DrawButton(rect, selected);

    // ボタン中央に文字描画
    if (text)
    {
        DrawTextCenter(text, rect);
    }
}

//==================================================
// 文字描画
//==================================================
void GUI::DrawText(
    const std::wstring& text,
    float x,
    float y,
    const DirectX::XMFLOAT4& color)
{
    // 文字テクスチャ取得
    Texture* texture =
        m_font.GetTexture(text);

    if (!texture)
        return;

    float width =
        static_cast<float>(
            texture->GetWidth()
            );

    float height =
        static_cast<float>(
            texture->GetHeight()
            );

    // 文字描画
    DrawTexture(
        texture,
        {
            x,
            y,
            width,
            height
        },
        color
    );
}

//==================================================
// 中央揃え文字描画
//==================================================
void GUI::DrawTextCenter(
    const std::wstring& text,
    const GUIRect& rect,
    const DirectX::XMFLOAT4& color)
{
    Texture* texture =
        m_font.GetTexture(text);

    if (!texture)
        return;

    float width =
        static_cast<float>(
            texture->GetWidth()
            );

    float height =
        static_cast<float>(
            texture->GetHeight()
            );

    if (width <= 0.0f ||
        height <= 0.0f ||
        rect.width <= 0.0f ||
        rect.height <= 0.0f)
    {
        return;
    }

    // ボタンの範囲に収める
    float scale = 1.0f;

    if (width > rect.width)
        scale = rect.width / width;

    if (height * scale > rect.height)
        scale = rect.height / height;

    width *= scale;
    height *= scale;

    // 中央座標計算
    float x =
        rect.x +
        (rect.width - width) * 0.5f;

    float y =
        rect.y +
        (rect.height - height) * 0.5f;

    DrawTexture(
        texture,
        {
            x,
            y,
            width,
            height
        },
        color
    );
}

//==================================================
// ホバー判定
//==================================================
bool GUI::IsHover(
    const GUIRect& rect) const
{
    if (!m_mouseValid)
        return false;

    return
        m_mousePos.x >= rect.x &&
        m_mousePos.x < rect.x + rect.width &&
        m_mousePos.y >= rect.y &&
        m_mousePos.y < rect.y + rect.height;
}

//==================================================
// クリック判定
//==================================================
bool GUI::IsClicked(
    const GUIRect& rect) const
{
    return
        m_mouseTrigger &&
        IsHover(rect);
}