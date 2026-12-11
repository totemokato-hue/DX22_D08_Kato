#include "UPaul.h"

UPaul::UPaul()
    : StageObject("Assets/Model/Map/U_Paul_1.fbx")
{
}

UPaul::~UPaul()
{
}

void UPaul::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = 0.5f + y;
    m_collision.center.z = z;

}

void UPaul::SetScale(float x, float y, float z)
{
    m_scale.x = 0.05f * x;
    m_scale.y = 0.15f * y;
    m_scale.z = 0.1f * z;

    m_collision.size.x = 2.0f * x / 3;
    m_collision.size.y = 2.75f * y / 3;
    m_collision.size.z = 0.5f * z / 3;
}
