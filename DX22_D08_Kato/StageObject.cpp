#include "StageObject.h"
#include "ShaderList.h"
#include "DirectX.h"
#include <utility>

StageObject::StageObject(const char* modelname)
    : m_pos(0.0f, 0.0f, 0.0f)
    , m_scale(1.0f, 1.0f, 1.0f)
    , m_rotate(0.0f, 0.0f, 0.0f)
    , m_collision{ DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f), DirectX::XMFLOAT3(1.0f, 1.0f, 1.0f) }
    , m_pModel(nullptr)
{
    m_pModel = new Model();

    if (!m_pModel->Load(modelname, 1.0f))
    {
        MessageBox(NULL, "error", "StageObject.cpp", MB_OK);
    }
}

StageObject::~StageObject()
{
    if (m_pModel)
    {
        delete m_pModel;
        m_pModel = nullptr;
    }
}

void StageObject::Update()
{
}

void StageObject::Draw()
{
    if (!m_pModel)
        return;

    DrawModel(false, 1.0f);

#if _DEBUG
    Collision::Draw(m_collision, DirectX::XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f));
#endif
}

//==================================================
// 配置プレビュー描画
//==================================================
void StageObject::DrawPreview(float opacity)
{
    if (!m_pModel || !GetContext())
        return;

    // 描画前のブレンド・深度設定を保存
    ID3D11DeviceContext* context = GetContext();
    ID3D11BlendState* oldBlend = nullptr;
    ID3D11DepthStencilState* oldDepth = nullptr;
    FLOAT oldFactor[4]{};
    UINT oldMask = 0;
    UINT oldStencil = 0;
    context->OMGetBlendState(&oldBlend, oldFactor, &oldMask);
    context->OMGetDepthStencilState(&oldDepth, &oldStencil);

    // 半透明描画・深度書き込みなし
    SetBlendMode(BLEND_ALPHA);
    SetDepthTest(DEPTH_READONLY);
    DrawModel(true, opacity);

    // 元の描画状態に戻す
    context->OMSetBlendState(oldBlend, oldFactor, oldMask);
    context->OMSetDepthStencilState(oldDepth, oldStencil);
    SAFE_RELEASE(oldBlend);
    SAFE_RELEASE(oldDepth);
}

void StageObject::DrawModel(bool preview, float opacity)
{
    if (!m_pModel)
        return;

    // モデル表示するためのワールド行列を計算
    DirectX::XMFLOAT4X4 fWorld;
    DirectX::XMMATRIX World;
    DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
    DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
    DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(m_rotate.x));
    DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(m_rotate.y));
    DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(m_rotate.z));
    DirectX::XMMATRIX R = Rx * Ry * Rz;
    World = S * R * T;
    World = DirectX::XMMatrixTranspose(World);
    DirectX::XMStoreFloat4x4(&fWorld, World);

    ShaderList::SetWorld(fWorld);

    m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
    m_pModel->SetPixelShader(ShaderList::GetPS(
        preview ? ShaderList::PS_PREVIEW : ShaderList::PS_LAMBERT));

    for (int i = 0; i < m_pModel->GetMeshNum(); ++i)
    {
        const Model::Mesh* mesh = m_pModel->GetMesh(i);
        Model::Material material = *m_pModel->GetMaterial(mesh->materialID);

        // 元のマテリアルは変更せず、コピーの透明度だけ変更する
        if (preview)
            material.diffuse.w = opacity;

        ShaderList::SetMaterial(material);
        m_pModel->Draw(i);
    }
}

void StageObject::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y;
    m_collision.center.z = z;
}

void StageObject::SetScale(float x, float y, float z)
{
    m_scale.x = x;
    m_scale.y = y;
    m_scale.z = z;

    m_collision.size.x = 1.0f * x;
    m_collision.size.y = 1.0f * y;
    m_collision.size.z = 1.0f * z;
}

void StageObject::SetRotate(float x, float y, float z)
{
    m_rotate.x = x;
    m_rotate.y = y;
    m_rotate.z = z;

    if (y == 90.0f || y == -90.0f)
    {
        std::swap(m_collision.size.x, m_collision.size.z);
    }
}
