#include "Gimmick.h"
#include "player.h"
#include "Geometory.h"
#include "Input.h"

using namespace DirectX;

// コンストラクタ
Gimmick::Gimmick(Type type)
    : m_type(type)
    , m_pos(0.0f, 0.0f, 0.0f)
    , m_scale(1.0f, 1.0f, 1.0f)
    , m_collision{
        XMFLOAT3(0.0f, 0.0f, 0.0f),
        XMFLOAT3(1.0f, 1.0f, 1.0f)
    }
    , m_angle(90.0f)
    , m_isTouch(false)
{
    // ギミックごとの大きさ設定
    switch (m_type)
    {
    case TRAMPOLINE:
        SetScale(2.0f, 0.5f, 2.0f);
        break;

    case FIRE_HYDRANT:
        SetScale(1.0f, 2.0f, 1.0f);
        break;
    }
}

// デストラクタ
Gimmick::~Gimmick()
{
}

// 更新処理
void Gimmick::Update(
    Player* player,
    const DirectX::XMFLOAT3& oldPos)
{
    if (player == nullptr)
    {
        return;
    }

    // ESCキーでリセット
    if (IsKeyTrigger(VK_ESCAPE))
    {
        Reset();
        return;
    }

    switch (m_type)
    {
        // トランポリン
    case TRAMPOLINE:
    {
        // 上から乗ったら半分のパワーで跳ねる
        player->Bounce(m_collision, oldPos);

        break;
    }

    // 消火栓
    case FIRE_HYDRANT:
    {
        Collision::Box playerBox =
            player->GetCollisionBox();

        // プレイヤーとの当たり判定
        Collision::Result result =
            Collision::Hit(playerBox, m_collision);

        if (result.isHit)
        {
            // 接触した瞬間だけ方向転換
            if (!m_isTouch)
            {
                if (player->ChangeDirection(m_angle))
                {
                    m_isTouch = true;
                }
            }
        }
        else
        {
            // 離れたら再使用可能
            m_isTouch = false;
        }

        break;
    }
    }
}

// 描画処理
void Gimmick::Draw()
{
    // 拡大行列
    XMMATRIX S = XMMatrixScaling(
        m_scale.x,
        m_scale.y,
        m_scale.z
    );

    // 移動行列
    XMMATRIX T = XMMatrixTranslation(
        m_pos.x,
        m_pos.y,
        m_pos.z
    );

    // ワールド行列
    XMMATRIX world = S * T;

    // 行列の変換
    XMFLOAT4X4 fworld;

    XMStoreFloat4x4(
        &fworld,
        XMMatrixTranspose(world)
    );

    Geometory::SetWorld(fworld);

    // ギミックごとの描画
    switch (m_type)
    {
    case TRAMPOLINE:
        Geometory::DrawBox();
        break;

    case FIRE_HYDRANT:
        Geometory::DrawBox();
        break;
    }
}

// リセット処理
void Gimmick::Reset()
{
    m_isTouch = false;
}

// 座標設定
void Gimmick::SetPos(float x, float y, float z)
{
    m_pos = XMFLOAT3(x, y, z);

    // 当たり判定の座標も更新
    m_collision.center = m_pos;
}

// 大きさ設定
void Gimmick::SetScale(float x, float y, float z)
{
    m_scale = XMFLOAT3(x, y, z);

    // 当たり判定の大きさも更新
    m_collision.size = m_scale;
}