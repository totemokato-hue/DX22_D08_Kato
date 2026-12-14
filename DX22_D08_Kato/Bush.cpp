#include "Bush.h"

Bush::Bush()
    : StageObject("Assets/Model/Map/Green_Bush.fbx")
{
}

Bush::~Bush()
{
}

void Bush::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 0.7f;
    m_collision.center.z = z;

}

void Bush::SetScale(float x, float y, float z)
{
    m_scale.x = x * 0.3f;
    m_scale.y = y * 0.4f;
    m_scale.z = z * 0.3f;

   // m_collision.center.y += m_collision.size.y;
    //m_collision.center.z -= m_scale.z * 6.0f;

    m_collision.size.x = (5.0f * x) / 2;
    m_collision.size.y = (2.5f * y) / 2;
    m_collision.size.z = (1.5f * z) / 2;
}
