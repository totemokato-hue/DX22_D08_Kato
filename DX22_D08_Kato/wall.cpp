#include "wall.h"
#include "Geometory.h"
#include "ShaderList.h"
#include "Collision.h"

Wall::Wall()
	:m_pModel(nullptr)
	, m_pos(0.0f, 0.0f, 0.0f)
	, m_scale(1.0f, 1.0f, 1.0f)
	, m_collision{DirectX::XMFLOAT3(0.0f,0.0f,0.0f),DirectX::XMFLOAT3(1.0f,1.0f,1.0f) }
{
	m_pModel = new Model();

	if (!m_pModel->Load("Assets/Model/Map/box_1.fbx", 1.0f))
	{
		MessageBox(NULL, "error", "wall model failed", MB_OK);
	}
}

Wall::~Wall()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void Wall::Update()
{
}

void Wall::Draw()
{
    // 拡大行列
    DirectX::XMMATRIX S = DirectX::XMMatrixScaling(
        m_scale.x,
        m_scale.y,
        m_scale.z
    );

    // 移動行列
    DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
        m_pos.x,
        m_pos.y,
        m_pos.z
    );

    // ワールド行列
    DirectX::XMMATRIX world = S * T;

    // XMMATRIXからXMFLOAT4X4に変換
    DirectX::XMFLOAT4X4 fworld;

    DirectX::XMStoreFloat4x4(
        &fworld,
        DirectX::XMMatrixTranspose(world)
    );

    // ワールド行列を設定
    ShaderList::SetWorld(fworld);

    // 頂点シェーダー
    m_pModel->SetVertexShader(
        ShaderList::GetVS(ShaderList::VS_WORLD)
    );

    // ピクセルシェーダー
    m_pModel->SetPixelShader(
        ShaderList::GetPS(ShaderList::PS_LAMBERT)
    );

    // モデルを描画
    for (int i = 0; i < m_pModel->GetMeshNum(); i++)
    {
        const Model::Mesh* mesh = m_pModel->GetMesh(i);

        Model::Material material =
            *m_pModel->GetMaterial(mesh->materialID);

        ShaderList::SetMaterial(material);

        m_pModel->Draw(i);
    }

#ifdef _DEBUG
	Collision::Draw(
		m_collision,
		DirectX::XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f)
	);
#endif
}

void Wall::SetPos(float x, float y, float z)
{
	m_pos.x = x;
	m_pos.y = y;
	m_pos.z = z;

	m_collision.center.x = x;
	m_collision.center.y = y;
	m_collision.center.z = z;
}

void Wall::SetScale(float x, float y, float z)
{
	m_scale.x = x;
	m_scale.y = y;
	m_scale.z = z;

	m_collision.size.x = 1.0f * x;
	m_collision.size.y = 1.0f * y;
	m_collision.size.z = 1.0f * z;
}
