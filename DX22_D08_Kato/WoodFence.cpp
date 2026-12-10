#include "WoodFence.h"

WoodFence::WoodFence()
    : StageObject("Assets/Model/Map/Wood_Fence.fbx")
{
}

WoodFence::~WoodFence()
{
}

void WoodFence::SetPos(float x, float y, float z)
{
    m_pos.x = 4.0f + x;
    m_pos.y = y;
    m_pos.z = 6.0f + z;

    m_collision.center.x = x + 0.2f;
    m_collision.center.y = y + 0.7f;
    m_collision.center.z = z - 0.15f;

}

void WoodFence::SetScale(float x, float y, float z)
{
    m_scale.x = 0.3f * x;
    m_scale.y = 0.3f * y;
    m_scale.z = 0.3f * z;

    m_collision.size.x = 0.3f * x;
    m_collision.size.y = 1.5f * y;
    m_collision.size.z = 4.5f * z;
}
