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
    m_collision.center.y = y + 0.7f;
    m_collision.center.z = z - 1.0f;

}

void Siso::SetScale(float x, float y, float z)
{
    m_scale.x = 0.3f * x;
    m_scale.y = 0.3f * y;
    m_scale.z = 0.3f * z;

    m_collision.size.x = 0.7f * x;
    m_collision.size.y = 2.0f * y;
    m_collision.size.z = 4.5f * z;
}
