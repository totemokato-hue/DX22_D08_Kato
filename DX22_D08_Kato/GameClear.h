#pragma once
#include"Texture.h"
class GameClearUI
{
public:
	GameClearUI();
	~GameClearUI();

	void Update();

	void Draw();

private:
	Texture* m_pGameClearTex;
};