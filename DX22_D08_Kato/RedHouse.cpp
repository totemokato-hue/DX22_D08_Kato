#include "RedHouse.h"

RedHouse::RedHouse()
	: StageObject("Assets/Model/Map/Red_House.fbx")
{
}

RedHouse::~RedHouse()
{
}

void RedHouse::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 2.0f;
    m_collision.center.z = z - 0.6f;

}

void RedHouse::SetScale(float x, float y, float z)
{
    m_scale.x = 0.1f * x;
    m_scale.y = 0.1f * y;
    m_scale.z = 0.1f * z;

    m_collision.size.x = 3.5f * x;
    m_collision.size.y = 3.0f * y;
    m_collision.size.z = 3.5f * z;
}

