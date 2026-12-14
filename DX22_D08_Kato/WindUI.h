#pragma once
#include"Texture.h"
class WindUI
{
public:
	WindUI();
	~WindUI();

	void Update();

	void Draw();

private:
	Texture* m_pWindTex;
	Texture* m_pWindArrow;
};