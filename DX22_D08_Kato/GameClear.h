#pragma once
#include"Texture.h"
class GameClearUI
{
public:
	GameClearUI();
	~GameClearUI();

	void Update();

	void Draw();

	void Draw_2();

	void Draw_3();

	void Draw_4();
private:
	Texture* m_pGameClearTex;
	Texture* m_pGameClearTex_2;
	Texture* m_pGameClearTex_3;
	Texture* m_pGameClearTex_4;
};