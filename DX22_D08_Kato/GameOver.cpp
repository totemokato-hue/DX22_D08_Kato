#include "GameOver.h"
#include"DirectX.h"
#include"ShaderList.h"
#include"Sprite.h"
GameOverUI::GameOverUI()
	:m_pGameOverTex(nullptr)
{
	m_pGameOverTex = new Texture();
	if (FAILED(m_pGameOverTex->Create("Assets/Texture/gameover.png")))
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
}

void GameOverUI::Update()
{
}

void GameOverUI::Draw()
{
	//フレームとゲージの表示設定
	DirectX::XMFLOAT2 pos = { 500.0f,400.0f };
	DirectX::XMFLOAT2 size = { 300.0f,200.0f };
	DirectX::XMMATRIX mat;
	DirectX::XMFLOAT4X4 fmat;
	Texture* pTexture[] = { m_pGameOverTex };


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
