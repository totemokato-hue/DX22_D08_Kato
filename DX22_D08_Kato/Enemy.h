#pragma once

#include <DirectXMath.h>
#include "Collision.h"
#include "Model.h"

class HitStop;

class Enemy
{
private:
    Model* m_pModel;
    DirectX::XMFLOAT3 m_pos;
    DirectX::XMFLOAT3 m_scale;
    Collision::Box m_collision;

    bool m_isAlive;

    HitStop* m_pHitStop;

    // ‚«”ò‚Ñˆ——p
    DirectX::XMFLOAT3 m_velocity{};
    DirectX::XMFLOAT3 m_rotate{};
    DirectX::XMFLOAT3 m_startPos{};

    // ‚«”ò‚Ñ’†‚©
    bool m_isFlying = false;

public:
    Enemy();
    ~Enemy();

    void Update();
    void Draw();

    void SetPos(float x, float y, float z);
    void SetScale(float x, float y, float z);

    const Collision::Box& GetCollisionBox() const
    {
        return m_collision;
    }

    bool IsAlive() const
    {
        return m_isAlive;
    }

    void Hit(const DirectX::XMFLOAT3& velocity);
    void Reset(); // “G‚ğ•œŠˆ‚³‚¹‚é

    void SetHitStop(HitStop* pHitStop);
    bool GetHit();
};

