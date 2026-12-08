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

    void Hit();   //ÉvÉåÉCÉÑÅ[Ç…ìñÇΩÇ¡ÇΩÇ©
    void Reset(); // ìGÇïúäàÇ≥ÇπÇÈ

    void SetHitStop(HitStop* pHitStop);
};

