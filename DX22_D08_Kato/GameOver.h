#pragma once
#include"Texture.h"
class GameOverUI
{
public:
	GameOverUI();
	~GameOverUI();

	void Update();

	void Draw();

	void Draw_2();

	void Draw_3();

private:
	Texture* m_pGameOverTex;
	Texture* m_pGameOverTex_2;
	Texture* m_pGameOverTex_3;
};