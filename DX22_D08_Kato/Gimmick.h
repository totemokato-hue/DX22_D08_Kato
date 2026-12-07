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

	float m_angle;
	bool m_isTouch;

};