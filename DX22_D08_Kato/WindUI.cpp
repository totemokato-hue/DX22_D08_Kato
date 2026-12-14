#include "WindUI.h"
#include"DirectX.h"
#include"ShaderList.h"
#include"Sprite.h"
WindUI::WindUI()
	:m_pWindTex(nullptr),m_pWindArrow(nullptr)
{
	m_pWindTex = new Texture();
	m_pWindArrow = new Texture();

	if (FAILED(m_pWindTex->Create("Assets/Texture/Windmeter_Frame.png")))
	{
		MessageBox(NULL, "Texture load failed.WindmeterFrame.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pWindArrow->Create("Assets/Texture/WindArrow.png")))
	{
		MessageBox(NULL, "Texture load failed.WindArrow.cpp", "Error", MB_OK);
	}
}

WindUI::~WindUI()
{
	if (m_pWindTex)
	{
		delete m_pWindTex;
		m_pWindTex = nullptr;
	}

	if (m_pWindArrow)
	{
		delete m_pWindArrow;
		m_pWindArrow = nullptr;
	}
}

void WindUI::Update()
{
}

void WindUI::Draw()
{
	
	DirectX::XMFLOAT4X4 view, proj;

	DirectX::XMMATRIX mView = DirectX::XMMatrixLookAtLH(
		DirectX::XMVectorSet(0.0f, 0.0f, -1.0f, 1.0f),
		DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f),
		DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
	);
	DirectX::XMMATRIX mProj =
		DirectX::XMMatrixOrthographicOffCenterLH(
			0.0f,
			1280.0f,
			720.0f,
			0.0f,
			0.1f,
			100.0f
		);
	// 行列を転置して格納
	DirectX::XMStoreFloat4x4(
		&view, DirectX::XMMatrixTranspose(mView));

	DirectX::XMStoreFloat4x4(
		&proj, DirectX::XMMatrixTranspose(mProj));
	// スプライトにカメラ行列を設定
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	// 2D表示時は深度テストを無効にする
	SetDepthTest(DEPTH_DISABLE);
	//==============================
	// 1枚目：風のUI
	//==============================
	DirectX::XMMATRIX S =
		DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);

	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(
			1100.0f, 70.0f, 1.0f
		);
	DirectX::XMMATRIX R = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(0.0f));
	DirectX::XMFLOAT4X4 fmat;

	DirectX::XMStoreFloat4x4(
		&fmat,
		DirectX::XMMatrixTranspose(S * R * T)
	);

	Sprite::SetWorld(fmat);
	Sprite::SetSize({ 300.0f, 200.0f });
	Sprite::SetTexture(m_pWindTex);
	Sprite::SetOffset({ 0.0f, 0.0f });

	Sprite::Draw();

	//==============================
	// 2枚目：風向きの矢印
	//==============================

	// 無風の場合は矢印を表示しない
	if (!m_pWind ||
		m_pWind->GetSpeed() <= 0.0f ||
		m_pWind->GetDirection() == Wind::NONE)
	{
		return;
	}

	// 風向きによって矢印の角度を変更
	float angle = 90.0f;

	if (m_pWind->GetDirection() == Wind::LEFT)
	{
		angle = -90.0f;
	}

	// 矢印の表示位置
	T = DirectX::XMMatrixTranslation(
		1020.0f, 70.0f, 1.0f
	);

	// 矢印の回転
	R = DirectX::XMMatrixRotationZ(
		DirectX::XMConvertToRadians(angle)
	);

	// ワールド行列の設定
	DirectX::XMStoreFloat4x4(
		&fmat,
		DirectX::XMMatrixTranspose(S * R * T)
	);

	Sprite::SetWorld(fmat);
	Sprite::SetSize({ 100.0f, 100.0f });
	Sprite::SetTexture(m_pWindArrow);
	Sprite::SetOffset({ 0.0f, 0.0f });

	Sprite::Draw();

}

// 風クラスの設定
void WindUI::SetWind(const Wind* pWind)
{
	m_pWind = pWind;
}