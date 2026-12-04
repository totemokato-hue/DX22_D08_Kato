#pragma once
#include "camera.h"
#include "player.h"
#include "GamePad.h"

class CameraPlayer : public Camera {
private:
	float m_radXZ;
	float m_radius;
	Player* m_pPlayer;//追いかけるプレイヤー
	float height;
	float lookRadius;
	float lookHeight;
	float side;

	GamePad* m_pGamePad;

public:
	//基本の処理
	CameraPlayer();
	~CameraPlayer();

	void Update() final;

	void SetPlayer(Player* player);

	void SetGamePad(GamePad* pGamePad);
};