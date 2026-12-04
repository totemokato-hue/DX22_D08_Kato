
//TopCamera/h
#pragma once
#include"camera.h"
#include"Input.h"
#include"Defines.h"
#include"ForcusPoint.h"
#include"player.h"
#include "GamePad.h"
class TopCamera : public Camera
{
public:

	
	TopCamera();
	~TopCamera();

	void Update() final;
	void SetForcus(ForcusPoint* point);

	void SetPlayer(Player* player);


	void RestPathPosition();

	void SetGamePad(GamePad* pGamePad);

private:
	ForcusPoint* m_Point;
	
	Player* m_pPlayer;
	float m_pathDistance;
	float m_fixedY;

	GamePad* m_pGamePad;

	//現在の移動速度
	float m_currentSpeed;

	// 1フレームあたりの加速度
	float m_acceleration;

	// 最高速度
	float m_maxSpeed;

	// 前フレームの移動方向
	int m_previousDirection;
};