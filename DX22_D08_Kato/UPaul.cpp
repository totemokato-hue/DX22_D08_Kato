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
    m_collision.center.y = 1.0f + y;
    m_collision.center.z = z;

}

void UPaul::SetScale(float x, float y, float z)
{
    m_scale.x = 0.3f * x;
    m_scale.y = 0.3f * y;
    m_scale.z = 0.3f * z;

    m_collision.size.x = 3.0f * x;
    m_collision.size.y = 2.3f * y;
    m_collision.size.z = 0.5f * z;
}
