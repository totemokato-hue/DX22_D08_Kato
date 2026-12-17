#pragma once

#include <DirectXMath.h>
#include "Collision.h"
#include "Model.h"
#include "Texture.h"

class HitStop;

class Enemy
{
private:
    Model* m_pModel;
    DirectX::XMFLOAT3 m_pos;
    DirectX::XMFLOAT3 m_scale;
    Collision::Box m_collision;

    // 敵専用テクスチャ
    Texture* m_pEnemyTexture = nullptr;

    bool m_isAlive;

    HitStop* m_pHitStop;

    // 吹き飛び処理用
    DirectX::XMFLOAT3 m_velocity{};
    DirectX::XMFLOAT3 m_rotate{};
    DirectX::XMFLOAT3 m_startPos{};

    // 吹き飛び中か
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
    void Reset(); // 敵を復活させる

    void SetHitStop(HitStop* pHitStop);
    bool GetHit();
};

