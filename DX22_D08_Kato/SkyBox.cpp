#include "SkyBox.h"

SkyBox::SkyBox()
    : m_pTex(nullptr)
    , m_pos(0.0f, 0.0f, 0.0f)
    , m_Scale(1.0f, 1.0f, 1.0f)
    , m_loaded(false)
{
    m_pTex = new Texture;

    // 既存の360度パノラマ画像
    if (SUCCEEDED(m_pTex->Create(
        "Assets/Texture/SkyBox2.png")))
    {
        m_loaded = true;
    }
    else
    {
        MessageBox(
            NULL,
            "SkyBox texture load failed",
            "Error",
            MB_OK
        );
    }
}

SkyBox::~SkyBox()
{
    delete m_pTex;
    m_pTex = nullptr;
}

void SkyBox::Draw()
{
    if (!m_loaded)
    {
        return;
    }

    // スケール
    DirectX::XMMATRIX S =
        DirectX::XMMatrixScaling(
            m_Scale.x,
            m_Scale.y,
            m_Scale.z
        );

    // 移動
    DirectX::XMMATRIX T =
        DirectX::XMMatrixTranslation(
            m_pos.x,
            m_pos.y,
            m_pos.z
        );

    // ワールド行列
    DirectX::XMMATRIX mat = S * T;

    DirectX::XMFLOAT4X4 fMat;

    DirectX::XMStoreFloat4x4(
        &fMat,
        DirectX::XMMatrixTranspose(mat)
    );

    Geometory::SetWorld(fMat);

    // スカイボックス描画
    Geometory::DrawSkyBox(m_pTex, m_offsetY);
}

void SkyBox::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;
}

void SkyBox::SetScale(float x, float y, float z)
{
    m_Scale.x = x;
    m_Scale.y = y;
    m_Scale.z = z;
}

void SkyBox::SetOffsetY(float offsetY)
{
    m_offsetY = offsetY;
}
