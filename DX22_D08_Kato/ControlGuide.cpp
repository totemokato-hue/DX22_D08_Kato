#include "ControlGuide.h"
#include "Sprite.h"

using namespace DirectX;

// コンストラクタ
ControlGuide::ControlGuide()
    : m_pTexture(nullptr)
    , m_pos(210.0f, 360.0f)
    , m_size(400.0f, 280.0f)
    , m_isVisible(true)
{
    // 操作説明画像の読み込み
    m_pTexture = new Texture();

    if (FAILED(m_pTexture->Create("Assets/Texture/ControlGuide.png")))
    {
        MessageBoxA(
            NULL,
            "ControlGuide.png Load Error",
            "Error",
            MB_OK
        );

        delete m_pTexture;
        m_pTexture = nullptr;
    }
}

// デストラクタ
ControlGuide::~ControlGuide()
{
    delete m_pTexture;
    m_pTexture = nullptr;
}

// 描画処理
void ControlGuide::Draw()
{
    // 非表示または画像がない場合
    if (!m_isVisible || !m_pTexture)
    {
        return;
    }

    //==================================================
    // 行列設定
    //==================================================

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

    XMStoreFloat4x4(
        &projection,
        XMMatrixTranspose(
            XMMatrixOrthographicOffCenterLH(
                0.0f, 1280.0f,
                0.0f, 720.0f,
                0.0f, 1.0f
            )
        )
    );

    Sprite::SetWorld(world);
    Sprite::SetView(view);
    Sprite::SetProjection(projection);

    //==================================================
    // シェーダー設定
    //==================================================

    Sprite::SetVertexShader(nullptr);
    Sprite::SetPixelShader(nullptr);

    //==================================================
    // テクスチャ設定
    //==================================================

    Sprite::SetTexture(m_pTexture);

    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });

    Sprite::SetColor(
        { 1.0f, 1.0f, 1.0f, 1.0f }
    );

    //==================================================
    // 座標・サイズ設定
    //==================================================

    Sprite::SetOffset(m_pos);
    Sprite::SetSize(m_size);

    // 描画
    Sprite::Draw();
}

// 座標設定
void ControlGuide::SetPos(float x, float y)
{
    m_pos = XMFLOAT2(x, y);
}

// サイズ設定
void ControlGuide::SetSize(float width, float height)
{
    m_size = XMFLOAT2(width, height);
}

// 表示切り替え
void ControlGuide::SetVisible(bool visible)
{
    m_isVisible = visible;
}