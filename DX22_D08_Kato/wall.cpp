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
}

Wall::~Wall()
{
}

void Wall::Update()
{
}

void Wall::Draw()
{
	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
	DirectX::XMMATRIX mat = S * T;

	//変換行列をGPUに渡すための前処理
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMFLOAT4X4 fMat;
	DirectX::XMStoreFloat4x4(&fMat, mat);

	//描画処理
	Geometory::SetWorld(fMat);
	Geometory::DrawBox();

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
