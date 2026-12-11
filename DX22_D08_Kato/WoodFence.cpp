#include "WoodFence.h"

WoodFence::WoodFence()
    : StageObject("Assets/Model/Map/Fence_wood_1.fbx")
{
}

WoodFence::~WoodFence()
{
}

void WoodFence::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y + 0.5f;
    m_collision.center.z = z;

}

void WoodFence::SetScale(float x, float y, float z)
{
    m_scale.x = 0.15f * x;
    m_scale.y = 0.15f * y;
    m_scale.z = 0.15f * z;

    m_collision.size.x = 3.7f * x;
    m_collision.size.y = 1.0f * y;
    m_collision.size.z = 0.2f * z;
}
