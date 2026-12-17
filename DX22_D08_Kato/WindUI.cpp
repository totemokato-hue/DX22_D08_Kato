#include "WindUI.h"
#include"DirectX.h"
#include"ShaderList.h"
#include"Sprite.h"
WindUI::WindUI()
	:m_pWindTex(nullptr),m_pWindArrow(nullptr),m_pNumberTex(nullptr),m_pMetersSecond(nullptr),m_pAnemometer_1(nullptr),m_pAnemometer_2(nullptr),m_pAnemometer_3(nullptr),number(3),alfha1(1.0f),alfha2(1.0f),alfha3(1.0f)
{
	m_pWindTex = new Texture();
	m_pWindArrow = new Texture();
	m_pNumberTex = new Texture();
	m_pMetersSecond = new Texture();
	m_pAnemometer_1 = new Texture();
	m_pAnemometer_2 = new Texture();
	m_pAnemometer_3 = new Texture();



	if (FAILED(m_pWindTex->Create("Assets/Texture/Windmeter_Frame.png")))
	{
		MessageBox(NULL, "Texture load failed.WindmeterFrame.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pWindArrow->Create("Assets/Texture/WindArrow.png")))
	{
		MessageBox(NULL, "Texture load failed.WindArrow.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pNumberTex->Create("Assets/Texture/Number.png")))
	{
		MessageBox(NULL, "Texture load failed.Number.cpp", "Error", MB_OK);
	}
	
	if (FAILED(m_pMetersSecond->Create("Assets/Texture/meters_per_second.png")))
	{
		MessageBox(NULL, "Texture load failed.meterpersecond.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pAnemometer_1->Create("Assets/Texture/Anemometer_1.png")))
	{
		MessageBox(NULL, "Texture load failed Anemometer_1", "Error", MB_OK);
	}

	if (FAILED(m_pAnemometer_2->Create("Assets/Texture/Anemometer_2.png")))
	{
		MessageBox(NULL, "Texture load failed.Anemometer_2", "Error", MB_OK);
	}

	if (FAILED(m_pAnemometer_3->Create("Assets/Texture/Anemometer_3.png")))
	{
		MessageBox(NULL, "Texture load failed.Anemometer_3", "Error", MB_OK);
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

	if (m_pNumberTex)
	{
		delete m_pNumberTex;
		m_pNumberTex = nullptr;
	}

	if (m_pAnemometer_1)
	{
		delete m_pAnemometer_1;
		m_pAnemometer_1 = nullptr;
	}

	if (m_pAnemometer_2)
	{
		delete m_pAnemometer_2;
		m_pAnemometer_2 = nullptr;
	}

	if (m_pAnemometer_3)
	{
		delete m_pAnemometer_3;
		m_pAnemometer_3 = nullptr;
	}
}

void WindUI::Update()
{
	number = 3;
	if (number <= 3)
	{
		alfha1 = 0.6f;
		alfha2 = 0.6f;
		alfha3 = 1.0f;
	}
	else if (number <= 6)
	{
		alfha1 = 0.6f;
		alfha2 = 1.0f;
		alfha3 = 0.6f;
	}
	 else if (number <= 9)
	{
		alfha1 = 1.0f;
		alfha2 = 0.6f;
		alfha3 = 0.6f;
	}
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
			1150.0f, 70.0f, 1.0f
		);
	DirectX::XMMATRIX R = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(0.0f));
	DirectX::XMFLOAT4X4 fmat;

	DirectX::XMStoreFloat4x4(
		&fmat,
		DirectX::XMMatrixTranspose(S * R * T)
	);

	Sprite::SetWorld(fmat);
	Sprite::SetSize({ 250.0f, 250.0f });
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
		1110.0f, 60.0f, 1.0f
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

	//===========================//
	// 数字の表示
	//===========================//


	// 画像は横4列、縦3行
	const float uvWidth = 1.0f / 4.0f;
	const float uvHeight = 1.0f / 3.0f;

	// 数字の列と行を計算
	int col = number % 4;
	int row = number / 4;

	// 数字画像のテクスチャを設定
	Sprite::SetTexture(m_pNumberTex);

	// 表示サイズ
	Sprite::SetSize({ 50.0f, 50.0f });

	// 表示位置
	T =
		DirectX::XMMatrixTranslation(
			1080.0f, 95.0f, 1.0f
		);
	DirectX::XMStoreFloat4x4(
		&fmat,
		DirectX::XMMatrixTranspose(S * T)
	);

	Sprite::SetWorld(fmat);
	Sprite::SetOffset({ 0.0f, 0.0f });

	// 表示する数字のUVを指定
	Sprite::SetUVPos({
		col * uvWidth,
		row * uvHeight
		});

	Sprite::SetUVScale({
		uvWidth,
		uvHeight
		});

	// 描画
	Sprite::Draw();

	// UV設定を元に戻す
	Sprite::SetUVPos({ 0.0f, 0.0f });
	Sprite::SetUVScale({ 1.0f, 1.0f });

	//===========================//
	// m/sの表示
	//===========================//
	T = DirectX::XMMatrixTranslation(
		1120.0f, 92.0f, 1.0f
	);
	DirectX::XMStoreFloat4x4(
		&fmat,
		DirectX::XMMatrixTranspose(S * T)
	);
	Sprite::SetTexture(m_pMetersSecond);
	Sprite::SetSize({ 60.0f, 60.0f });
	Sprite::SetWorld(fmat);
	Sprite::SetOffset({ 0.0f, 0.0f });

	Sprite::Draw();
	Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f });

	

		//風量の強さ表示
		T = DirectX::XMMatrixTranslation(
			1200.0f, 100.0f, 1.0f
		);
		DirectX::XMStoreFloat4x4(
			&fmat,
			DirectX::XMMatrixTranspose(S * T)
		);
		Sprite::SetTexture(m_pAnemometer_3);
		Sprite::SetSize({ 100.0f, 100.0f });
		Sprite::SetWorld(fmat);
		Sprite::SetOffset({ 0.0f, 0.0f });
		Sprite::SetColor({ 1.0f,1.0f,1.0f,alfha3 });
		Sprite::Draw();
		Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f });
		
		//風量の強さ表示
		T = DirectX::XMMatrixTranslation(
			1200.0f, 77.0f, 1.0f
		);
		DirectX::XMStoreFloat4x4(
			&fmat,
			DirectX::XMMatrixTranspose(S* T)
		);
		Sprite::SetTexture(m_pAnemometer_2);
		Sprite::SetSize({ 100.0f, 100.0f });
		Sprite::SetWorld(fmat);
		Sprite::SetOffset({ 0.0f, 0.0f });
		Sprite::SetColor({ 1.0f,1.0f,1.0f,alfha2});
		Sprite::Draw();

		//風量の強さ表示
		T = DirectX::XMMatrixTranslation(
			1200.0f, 55.0f, 1.0f
		);
		DirectX::XMStoreFloat4x4(
			&fmat,
			DirectX::XMMatrixTranspose(S* T)
		);
		Sprite::SetTexture(m_pAnemometer_1);
		Sprite::SetSize({ 100.0f, 100.0f });
		Sprite::SetWorld(fmat);
		Sprite::SetOffset({ 0.0f, 0.0f });
		Sprite::SetColor({ 1.0f,1.0f,1.0f,alfha1});
		Sprite::Draw();
		Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f});
}

// 風クラスの設定
void WindUI::SetWind(const Wind* pWind)
{
	m_pWind = pWind;
}