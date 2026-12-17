#pragma once
#include <DirectXMath.h>
#include "Collision.h"
#include "Model.h"

class Player;

class Gimmick
{
public:

    // ギミックの種類
    enum Type
    {
        TRAMPOLINE,
        FIRE_HYDRANT
    };

    Gimmick(Type type);
    ~Gimmick();

    void Update(
        Player* player,
        const DirectX::XMFLOAT3& oldPos
    );

    void Draw();
    void Reset();

    // 座標設定
    void SetPos(float x, float y, float z);

    // 当たり判定のサイズ設定
    void SetScale(float x, float y, float z);

    // モデルのサイズ設定
    void SetModelScale(float x, float y, float z);

    // モデルの回転設定
    void SetRotate(float x, float y, float z);

    // 水のサイズ設定
    void SetWaterSize(float width, float height);


    // 方向転換する角度
    void SetAngle(float angle)
    {
        m_angle = angle;
    }

    // 水の噴出距離
    void SetWaterDistance(float distance)
    {
        m_waterDistance = distance;
    }

    // 水の噴出方向
    void SetWaterAngle(float angle)
    {
        m_waterAngle = angle;
    }

    const Collision::Box& GetCollisionBox() const
    {
        return m_collision;
    }

private:

    Type m_type;

    // モデル
    Model* m_pModel;
    Model* m_pWaterModel;

    // 座標・サイズ・回転
    DirectX::XMFLOAT3 m_pos;
    DirectX::XMFLOAT3 m_scale;
    DirectX::XMFLOAT3 m_modelScale;
    DirectX::XMFLOAT3 m_rotate;

    // 本体の当たり判定
    Collision::Box m_collision;

    float m_angle;
    bool m_isTouch;

    // 水の設定
    float m_waterHeight;
    float m_waterWidth;
    float m_waterTime;

    // モデル読み込み
    Model* LoadModel(const char* file);

    // 共通モデル描画
    void DrawModel(
        Model* model,
        const DirectX::XMFLOAT3& pos,
        const DirectX::XMFLOAT3& scale,
        const DirectX::XMFLOAT3& rotate
    );

    // 水の噴出距離
    float m_waterDistance = 6.0f;

    // 水の噴出方向（Y軸の角度）
    float m_waterAngle = 0.0f;

    // 水のモデルの個数
    static constexpr int WATER_COUNT = 40;

    // 放物線上の座標を取得
    DirectX::XMFLOAT3 GetWaterPos(float t) const;

    // 水との当たり判定
    bool CheckWaterCollision(Player* player);

    void DrawWater();
};