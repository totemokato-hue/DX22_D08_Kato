#pragma once
#include"Texture.h"
class GameOverUI
{
public:
	GameOverUI();
	~GameOverUI();

	void Update();

	void Draw();

private:
	Texture* m_pGameOverTex;
};