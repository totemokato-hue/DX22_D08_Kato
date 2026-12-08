#include "Gimmick.h"
#include "player.h"
#include "Geometory.h"
#include "Input.h"
#include <cmath>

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
        // 水のアニメーション
        m_waterTime += 0.1f;

        // 水の当たり判定を更新
        UpdateWaterCollision();

        Collision::Box playerBox =
            player->GetCollisionBox();

        // 消火栓本体ではなく水との当たり判定
        Collision::Result result =
            Collision::Hit(playerBox, m_waterCollision);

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
            // 水から離れたら再使用可能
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

        // 噴き出す水
        DrawWater();
        break;
    }
}

// リセット処理
void Gimmick::Reset()
{
    m_isTouch = false;
    m_waterTime = 0.0f;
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

void Gimmick::UpdateWaterCollision()
{
    // 消火栓の上面座標
    float top = m_pos.y + m_scale.y * 0.5f;

    // 水の当たり判定の中心
    m_waterCollision.center = XMFLOAT3(
        m_pos.x,
        top + m_waterHeight * 0.5f,
        m_pos.z
    );

    // 水の当たり判定のサイズ
    m_waterCollision.size = XMFLOAT3(
        m_waterWidth,
        m_waterHeight,
        m_waterWidth
    );
}

void Gimmick::DrawWater()
{
    UpdateWaterCollision();

    // 水の噴出口
    float top = m_pos.y + m_scale.y * 0.5f;

    // 水の描画本数
    constexpr int WATER_COUNT = 60;

    for (int i = 0; i < WATER_COUNT; i++)
    {
        float angle =
            i * XM_2PI / WATER_COUNT;

        // 水の広がり
        float radius = m_waterWidth * 0.4f;

        // 水が上に流れるアニメーション
        float height = fmodf(
            m_waterTime + i * 0.17f,
            m_waterHeight
        );

        float x = m_pos.x + cosf(angle) * radius;
        float z = m_pos.z + sinf(angle) * radius;

        XMFLOAT3 start(
            x,
            top + height,
            z
        );

        XMFLOAT3 end(
            x,
            top + fminf(height + 0.4f, m_waterHeight),
            z
        );

        // 水色の線を描画
        Geometory::AddLine(
            start,
            end,
            XMFLOAT4(0.2f, 0.7f, 1.0f, 1.0f)
        );
    }

#ifdef _DEBUG

    // 水の当たり判定を表示
    Collision::Draw(
        m_waterCollision,
        XMFLOAT4(0.0f, 1.0f, 1.0f, 1.0f)
    );

#endif

    Geometory::DrawLines();
}