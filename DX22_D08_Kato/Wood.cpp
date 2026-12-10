#include "Wood.h"

Wood::Wood()
    : StageObject("Assets/Model/Map/Wood_1.fbx")
{
}

Wood::~Wood()
{
}

void Wood::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 3.0f;
    m_collision.center.z = z;

}

void Wood::SetScale(float x, float y, float z)
{
    m_scale.x = 0.15f * x;
    m_scale.y = 0.15f * y;
    m_scale.z = 0.15f * z;

    m_collision.size.x = 1.5f * x;
    m_collision.size.y = 6.0f * y;
    m_collision.size.z = 1.5f * z;
}
