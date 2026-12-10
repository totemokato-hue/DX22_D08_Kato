#include "StageObject.h"
#include "ShaderList.h"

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
	if (m_pModel) {

		//モデル表示するためのワールド行列を計算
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

		//シェーダーに必要なデータを設定
		ShaderList::SetWorld(fWorld);


		//モデルに使用する各種シェーダーを設定
		m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
		m_pModel->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

		

		//メッシュ別にモデルを表示
		for (int i = 0; i < m_pModel->GetMeshNum(); ++i) {

			//モデルメッシュを取得
			const Model::Mesh* mesh = m_pModel->GetMesh(i);

			//メッシュに割り当てられているマテリアルを取得
			Model::Material material = *m_pModel->GetMaterial(mesh->materialID);

			

			//シェーダーへマテリアルを設定
			ShaderList::SetMaterial(material);

			//モデルの描画(内部的に一括で行っていた描画処理をメッシュごとの描画処理に変更)
			m_pModel->Draw(i);
		}

#if _DEBUG
		Collision::Draw(m_collision, DirectX::XMFLOAT4(0.0f, 0.0f, 1.0f, 1.0f));
#endif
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
		float tmp = m_collision.size.x;
		m_collision.size.x = m_collision.size.z;
		m_collision.size.z = tmp;
	}
}

