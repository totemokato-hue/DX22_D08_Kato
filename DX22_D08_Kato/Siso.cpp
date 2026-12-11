#include "Siso.h"

Siso::Siso()
    : StageObject("Assets/Model/Map/SI-SO-1.fbx")
{
}

Siso::~Siso()
{
}

void Siso::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 0.35f;
    m_collision.center.z = z;

}

void Siso::SetScale(float x, float y, float z)
{
    m_scale.x = 0.15f * x;
    m_scale.y = 0.15f * y;
    m_scale.z = 0.15f * z;

    m_collision.size.x = 0.7f * x / 2;
    m_collision.size.y = 2.0f * y / 2;
    m_collision.size.z = 4.5f * z / 2;
}
