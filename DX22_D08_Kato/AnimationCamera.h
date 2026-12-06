#pragma once
#include"camera.h"
#include"player.h"
#include"Enemy.h"

class AnimeCamera : public Camera
{
public:

	//コンストラクタ
	AnimeCamera();

	//デストラクタ
	~AnimeCamera();

	void Update();

	//アニメーションパターン1
	void PatternUpdate1();

	//アニメーションパターン2
	void PatternUpdate2();
	
	//アニメーションパターン3
	void PatternUpdate3();

	//アニメーションパターン4
	void PatternUpdate4();

	//プレイヤーをセット
	void SetPlayer(Player* player);

	//エネミーをセット
	void SetEnemy(Enemy* enemy);

	//アニメスタート
	void StartAnime();

	//アニメーション中か否か
	bool Anime;

	//スタート
	bool Start;

private:
	Player* m_pPlayer;
	Enemy* m_pEnemy;
	float m_radXZ;
	float m_radius;
	float height;
	float m_radY;
	int m_AnimeFrame;

};