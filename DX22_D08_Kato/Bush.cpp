#include "Bush.h"

Bush::Bush()
    : StageObject("Assets/Model/Map/Bush.fbx")
{
}

Bush::~Bush()
{
}

void Bush::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = 0.5f + y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = 0.5f + y;
    m_collision.center.z = z;

}

void Bush::SetScale(float x, float y, float z)
{
    m_scale.x = (5.0f * x) / 2;
    m_scale.y = (2.5f * y) / 2;
    m_scale.z = (1.5f * z) / 2;

   // m_collision.center.y += m_collision.size.y;
    //m_collision.center.z -= m_scale.z * 6.0f;

    m_collision.size.x = (5.0f * x) / 2;
    m_collision.size.y = (2.5f * y) / 2;
    m_collision.size.z = (1.5f * z) / 2;
}
