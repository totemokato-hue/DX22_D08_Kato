#include "Paul.h"

Paul::Paul()
    : StageObject("Assets/Model/Map/Paul_1.fbx")
{
}

Paul::~Paul()
{
}

void Paul::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 1.0f;
    m_collision.center.z = z;

}

void Paul::SetScale(float x, float y, float z)
{
    m_scale.x = 0.3f * x;
    m_scale.y = 0.2f * y;
    m_scale.z = 0.3f * z;

    m_collision.size.x = 0.5f * x;
    m_collision.size.y = 2.0f * y;
    m_collision.size.z = 0.5f * z;
}
