#include "BrokenBlueCar.h"


BrokenBlueCar::BrokenBlueCar()
    : StageObject("Assets/Model/Map/Broken_blue_car.fbx")
{
}

BrokenBlueCar::~BrokenBlueCar()
{
}

void BrokenBlueCar::SetPos(float x, float y, float z)
{
    m_pos.x = x;
    m_pos.y = y;
    m_pos.z = z;

    m_collision.center.x = x;
    m_collision.center.y = y;
    m_collision.center.z = z;

}

void BrokenBlueCar::SetScale(float x, float y, float z)
{
    m_scale.x = 0.2f * x;
    m_scale.y = 0.2f * y;
    m_scale.z = 0.2f * z;

    m_collision.size.x = 2.0f * x;
    m_collision.size.y = 2.0f * y;
    m_collision.size.z = 2.5f * z;
}