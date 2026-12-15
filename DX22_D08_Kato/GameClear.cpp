#include "GameClear.h"
#include"DirectX.h"
#include"ShaderList.h"
#include"Sprite.h"
GameClearUI::GameClearUI()
	:m_pGameClearTex(nullptr), m_pGameClearTex_2(nullptr), m_pGameClearTex_3(nullptr), m_pGameClearTex_4(nullptr)
{
	m_pGameClearTex = new Texture();
	m_pGameClearTex_2 = new Texture();
	m_pGameClearTex_3 = new Texture();
	m_pGameClearTex_4 = new Texture();

	if (FAILED(m_pGameClearTex->Create("Assets/Texture/GameClear_1.png")))
	{
		MessageBox(NULL, "Texture load failed.gameclera.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pGameClearTex_2->Create("Assets/Texture/GameClear_2.png")))
	{
		MessageBox(NULL, "Texture load failed.gameclera.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pGameClearTex_3->Create("Assets/Texture/GameClear_3.png")))
	{
		MessageBox(NULL, "Texture load failed.gameclera.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pGameClearTex_4->Create("Assets/Texture/GameClear_4.png")))
	{
		MessageBox(NULL, "Texture load failed.gameclera.cpp", "Error", MB_OK);
	}
}

GameClearUI::~GameClearUI()
{
	if (m_pGameClearTex)
	{
		delete m_pGameClearTex;
		m_pGameClearTex = nullptr;
	}

	if (m_pGameClearTex_2)
	{
		delete m_pGameClearTex_2;
		m_pGameClearTex_2 = nullptr;
	}

	if (m_pGameClearTex_3)
	{
		delete m_pGameClearTex_3;
		m_pGameClearTex_3 = nullptr;
	}

	if (m_pGameClearTex_4)
	{
		delete m_pGameClearTex_4;
		m_pGameClearTex_4 = nullptr;
	}
}

void GameClearUI::Update()
{
}

void GameClearUI::Draw()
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
	// 2D表示時は深度テストを無効にする
	SetDepthTest(DEPTH_DISABLE);
	// スプライトにカメラ行列を設定
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	//フレームとゲージの表示設定
	DirectX::XMFLOAT2 pos = { 400.0f,400.0f };
	DirectX::XMFLOAT2 size = { 450.0f,450.0f };
	DirectX::XMMATRIX mat;
	DirectX::XMFLOAT4X4 fmat;
	Texture* pTexture[] = { m_pGameClearTex };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture[0]);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });

}

void GameClearUI::Draw_2()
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
	// 2D表示時は深度テストを無効にする
	SetDepthTest(DEPTH_DISABLE);
	// スプライトにカメラ行列を設定
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	//フレームとゲージの表示設定
	DirectX::XMFLOAT2 pos = { 400.0f,400.0f };
	DirectX::XMFLOAT2 size = { 450.0f,450.0f };
	DirectX::XMMATRIX mat;
	DirectX::XMFLOAT4X4 fmat;
	Texture* pTexture[] = { m_pGameClearTex_2 };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture[0]);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}

void GameClearUI::Draw_3()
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
	// 2D表示時は深度テストを無効にする
	SetDepthTest(DEPTH_DISABLE);
	// スプライトにカメラ行列を設定
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	//フレームとゲージの表示設定
	DirectX::XMFLOAT2 pos = { 400.0f,400.0f };
	DirectX::XMFLOAT2 size = { 450.0f,450.0f };
	DirectX::XMMATRIX mat;
	DirectX::XMFLOAT4X4 fmat;
	Texture* pTexture[] = { m_pGameClearTex_3 };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture[0]);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}

void GameClearUI::Draw_4()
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
	// 2D表示時は深度テストを無効にする
	SetDepthTest(DEPTH_DISABLE);
	// スプライトにカメラ行列を設定
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	//フレームとゲージの表示設定
	DirectX::XMFLOAT2 pos = { 400.0f,400.0f };
	DirectX::XMFLOAT2 size = { 450.0f,450.0f };
	DirectX::XMMATRIX mat;
	DirectX::XMFLOAT4X4 fmat;
	Texture* pTexture[] = { m_pGameClearTex_4 };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture[0]);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}
