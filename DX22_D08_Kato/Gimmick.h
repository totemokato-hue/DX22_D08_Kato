#pragma once
#include <DirectXMath.h>
#include "collision.h"

class Player;

class Gimmick
{

public:
	//ギミックの種類
	enum Type
	{
		TRAMPOLINE,		//トランポリン
		FIRE_HYDRANT	//消火栓
	};

	Gimmick(Type type);
		~Gimmick();

	void Update(
		Player* player,
		const DirectX::XMFLOAT3& oldPos
	);

	void Draw();
	void Reset();

	void SetPos(float x, float y, float z);
	void SetScale(float x, float y, float z);

	void SetAngle(float angle)
	{
		m_angle = angle;
	}

	const Collision::Box& GetCollisionBox() const
	{
		return m_collision;
	}

private:

	Type m_type;

	DirectX::XMFLOAT3 m_pos;
	DirectX::XMFLOAT3 m_scale;

	Collision::Box m_collision;

	// 水専用の当たり判定
	Collision::Box m_waterCollision;

	// 水の高さ
	float m_waterHeight = 5.0f;

	// 水の太さ
	float m_waterWidth = 1.0f;

	// 水のアニメーション用
	float m_waterTime = 0.0f;

	// 水の当たり判定を更新
	void UpdateWaterCollision();

	// 水の描画
	void DrawWater();

	float m_angle;
	bool m_isTouch;

};