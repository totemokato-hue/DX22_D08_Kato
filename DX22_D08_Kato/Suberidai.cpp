#include "Suberidai.h"

Suberidai::Suberidai()
    : StageObject("Assets/Model/Map/SUBERIDAI.fbx")
{
}

Suberidai::~Suberidai()
{
}

void Suberidai::SetPos(float x, float y, float z)
{
    m_pos.x = x - 12.25f;
    m_pos.y = y;
    m_pos.z = z - 23.0f;

    m_collision.center.x = x;
    m_collision.center.y = 1.0f + y;
    m_collision.center.z = 1.0f + z;

}

void Suberidai::SetScale(float x, float y, float z)
{
    m_scale.x = 0.3f * x;
    m_scale.y = 0.3f * y;
    m_scale.z = 0.3f * z;

    m_collision.size.x = 0.7f * x;
    m_collision.size.y = 2.0f * y;
    m_collision.size.z = 6.0f * z;
}
