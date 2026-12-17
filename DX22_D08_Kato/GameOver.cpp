#include "GameOver.h"
#include"DirectX.h"
#include"ShaderList.h"
#include"Sprite.h"
GameOverUI::GameOverUI()
	:m_pGameOverTex(nullptr),m_pGameOverTex_2(nullptr),m_pGameOverTex_3(nullptr)
{
	m_pGameOverTex = new Texture();
	m_pGameOverTex_2 = new Texture();
	m_pGameOverTex_3 = new Texture();

	if (FAILED(m_pGameOverTex->Create("Assets/Texture/GameOver_1.png")))
	{
		MessageBox(NULL, "Texture load failed.gameover.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pGameOverTex_2->Create("Assets/Texture/GameOver_2.png")))
	{
		MessageBox(NULL, "Texture load failed.gameover.cpp", "Error", MB_OK);
	}

	if (FAILED(m_pGameOverTex_3->Create("Assets/Texture/GameOver_3.png")))
	{
		MessageBox(NULL, "Texture load failed.gameover.cpp", "Error", MB_OK);
	}
}

GameOverUI::~GameOverUI()
{
	if (m_pGameOverTex)
	{
		delete m_pGameOverTex;
		m_pGameOverTex = nullptr;
	}

	if (m_pGameOverTex_2)
	{
		delete m_pGameOverTex_2;
		m_pGameOverTex_2 = nullptr;
	}

	if (m_pGameOverTex_3)
	{
		delete m_pGameOverTex_3;
		m_pGameOverTex_3 = nullptr;
	}
}

void GameOverUI::Update()
{
}

void GameOverUI::Draw()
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
	Texture* pTexture = { m_pGameOverTex };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}

void GameOverUI::Draw_2()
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
	Texture* pTexture = { m_pGameOverTex_2 };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}

void GameOverUI::Draw_3()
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
	Texture* pTexture = { m_pGameOverTex_3 };


	DirectX::XMMATRIX T =
		DirectX::XMMatrixTranslation(pos.x, pos.y, 1.0f);
	DirectX::XMMATRIX S;

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);
	mat = S * T;
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMStoreFloat4x4(&fmat, mat);

	Sprite::SetWorld(fmat);
	Sprite::SetSize(size);
	Sprite::SetTexture(pTexture);
	Sprite::SetOffset({ -0.5f, 0.0f });
	Sprite::Draw();


	Sprite::SetOffset({ 0.0f, 0.0f });
}
