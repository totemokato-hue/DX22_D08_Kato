#include "AnimationCamera.h"
#include"SceneManeger.h"
#include"Input.h"
#include "GamePad.h"
AnimeCamera::AnimeCamera()
:m_pPlayer(nullptr),m_pEnemy(nullptr),m_radius(7.0f),m_radXZ(DirectX::XMConvertToRadians(180.0f)),height(2.0f),m_AnimeFrame(0),Anime(true),m_radY(0.3),Start(true)
{
}

AnimeCamera::~AnimeCamera()
{

}

void AnimeCamera::Update()
{

}

void AnimeCamera::PatternUpdate1()
{
    using namespace DirectX;

    if (m_pPlayer == nullptr || Anime == false)
    {
        return;
    }

    // アニメーション開始時
    if (Start == true)
    {
        m_AnimeFrame = 0;
        Start = false;
        Anime = true;
    }

    // プレイヤーの座標を取得
    XMFLOAT3 playerPos = m_pPlayer->GetPos();

    // アニメーション時間
    constexpr int maxFrame = 180;

    // 開始角度：プレイヤーの斜め前
    constexpr float startAngle =
        XMConvertToRadians(-135.0f);

    // 終了角度：CameraPlayerの初期角度
    constexpr float endAngle = 0.0f;

    // SHOT_ANGLEと同じカメラ設定
    constexpr float targetRadius = 7.0f;
    constexpr float targetHeight = 4.0f;
    constexpr float targetLookRadius = 10.0f;
    constexpr float targetLookHeight = 0.5f;
    
    if (IsKeyPress(VK_SPACE))
    {
        Anime = false;
    }
    if (GamePad::GetInstance().IsPressed(GamePad::Button_A))
    {
        Anime = false;
    }

    // アニメーション進行度
    float t = static_cast<float>(m_AnimeFrame)
        / static_cast<float>(maxFrame - 1);

    if (t > 1.0f)
    {
        t = 1.0f;
    }

    // 最初と最後をゆっくりにする
    float ease = t * t * (3.0f - 2.0f * t);

    // プレイヤーの周りを回転
    m_radXZ = startAngle +
        (endAngle - startAngle) * ease;

    // カメラの距離・高さ
    m_radius = targetRadius;
    height = targetHeight;

    // 回転方向を求める
    float dirX = sinf(m_radXZ);
    float dirZ = cosf(m_radXZ);

    // ====================================
    // カメラ位置
    // ====================================

    m_pos.x = playerPos.x - dirX * m_radius;
    m_pos.y = playerPos.y + height;
    m_pos.z = playerPos.z - dirZ * m_radius;

    // ====================================
    // 注視点
    // ====================================

    // 最初はプレイヤー自身を見る
    // 最後はSHOT_ANGLEと同じ位置を見る
    float lookDistance = targetLookRadius * ease;
    float lookHeight = targetLookHeight * ease;

    m_look.x = playerPos.x + dirX * lookDistance;
    m_look.y = playerPos.y + lookHeight;
    m_look.z = playerPos.z + dirZ * lookDistance;

    // 上方向
    m_up = { 0.0f, 1.0f, 0.0f };

    // アニメーション更新
    m_AnimeFrame++;

    // アニメーション終了
    if (m_AnimeFrame >= maxFrame)
    {
        Anime = false;
        Start = true;
    }
    
}

void AnimeCamera::PatternUpdate2()
{
    if (m_pPlayer == nullptr ||
        m_pEnemy == nullptr ||
        Anime == false)
    {
        return;
    }

    if (Start == true)
    {
        m_radius = 7.0f;
        m_radXZ = DirectX::XMConvertToRadians(0.0f);
        height = 2.0f;
        m_radY = 0.3f;
    }
    Start = false;
    Anime = true;
    using namespace DirectX;

    // 敵とプレイヤーの位置
    XMFLOAT3 enemyPos =
        m_pEnemy->GetCollisionBox().center;

    XMFLOAT3 playerPos =
        m_pPlayer->GetPos();

    // アニメーション全体のフレーム数
    constexpr int maxFrame = 180;

    m_AnimeFrame++;

    if (IsKeyPress(VK_SPACE))
    {
        Anime = false;
    }
    if (GamePad::GetInstance().IsPressed(GamePad::Button_A))
    {
        Anime = false;
    }

    if (Anime == true)
    {
        // 0.0～1.0の進行割合
        float t =
            static_cast<float>(m_AnimeFrame) / maxFrame;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        // 最初と最後をゆっくりにする
        float ease = t * t * (3.0f - 2.0f * t);

        // 敵からプレイヤーへ注視点を移動
        m_look.x = enemyPos.x +
            (playerPos.x - enemyPos.x) * ease;

        m_look.y = enemyPos.y +
            (playerPos.y - enemyPos.y) * ease;

        m_look.z = enemyPos.z +
            (playerPos.z - enemyPos.z) * ease;

        // 敵からプレイヤーへの水平移動方向
        float dx = playerPos.x - enemyPos.x;
        float dz = playerPos.z - enemyPos.z;

        float length = sqrtf(dx * dx + dz * dz);

        if (length > 0.0001f)
        {
            dx /= length;
            dz /= length;
        }
        else
        {
            dx = 0.0f;
            dz = -1.0f;
        }

        // 45度の見下ろし角度
        constexpr float distance = 7.0f;
        constexpr float cameraAngle = 20.0f;

        float cameraHeight =
            tanf(XMConvertToRadians(cameraAngle)) * distance;

        // 注視点から後ろ・上にカメラを配置
        m_pos.x = m_look.x + dx * distance;

        m_pos.y = m_look.y + cameraHeight;

        m_pos.z = m_look.z + dz * distance;

    }
    // アニメーション終了
    if (m_AnimeFrame >= maxFrame)
    {
        Anime = false;
        Start = true;
    }
}

void AnimeCamera::PatternUpdate3()
{
    if (m_pPlayer == nullptr ||
        m_pEnemy == nullptr ||
        Anime == false)
    {
        return;
    }

    if (Start == true)
    {
        m_radius = 7.0f;
        m_radXZ = DirectX::XMConvertToRadians(0.0f);
        height = 2.0f;
        m_radY = 0.3f;
    }
    Start = false;
    Anime = true;
    using namespace DirectX;

    // 敵とプレイヤーの位置
    XMFLOAT3 enemyPos =
        m_pEnemy->GetCollisionBox().center;

    XMFLOAT3 playerPos =
        m_pPlayer->GetPos();

    // アニメーション全体のフレーム数
    constexpr int maxFrame = 180;

    m_AnimeFrame++;

    if (IsKeyPress(VK_SPACE))
    {
        Anime = false;
    }
    if (GamePad::GetInstance().IsPressed(GamePad::Button_A))
    {
        Anime = false;
    }

    if (Anime == true)
    {
        // 0.0～1.0の進行割合
        float t =
            static_cast<float>(m_AnimeFrame) / maxFrame;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        // 最初と最後をゆっくりにする
        float ease = t * t * (3.0f - 2.0f * t);

        // 敵からプレイヤーへ注視点を移動
        m_look.x = playerPos.x +
            (enemyPos.x - playerPos.x) * ease;

        m_look.y = playerPos.y +
            (enemyPos.y - playerPos.y) * ease;

        m_look.z = playerPos.z +
            (enemyPos.z - playerPos.z) * ease;

        // 敵からプレイヤーへの水平移動方向
        float dx = enemyPos.x - playerPos.x;
        float dz = enemyPos.z - playerPos.z;

        float length = sqrtf(dx * dx + dz * dz);

        if (length > 0.0001f)
        {
            dx /= length;
            dz /= length;
        }
        else
        {
            dx = 0.0f;
            dz = -1.0f;
        }

        // 45度の見下ろし角度
        constexpr float distance = 8.0f;
        constexpr float cameraAngle = 30.0f;

        float cameraHeight =
            tanf(XMConvertToRadians(cameraAngle)) * distance;

        // 注視点から後ろ・上にカメラを配置
        m_pos.x = m_look.x - dx * distance;

        m_pos.y = m_look.y + cameraHeight;

        m_pos.z = m_look.z - dz * distance;
    }

    // アニメーション終了
    if (m_AnimeFrame >= maxFrame)
    {
        Anime = false;
        Start = true;
    }
}

void AnimeCamera::PatternUpdate4()
{
    if (Anime == false)
    {
        return;
    }

    using namespace DirectX;

    // アニメーション開始時の初期化
    if (Start == true)
    {
        m_AnimeFrame = 0;
        Start = false;
    }

    // ステージの中心座標
    XMFLOAT3 stageCenter = { 0.0f, 0.0f, 0.0f };

    // カメラ設定
    constexpr float radius = 20.0f;
    constexpr float cameraHeight = 10.0f;

    // アニメーション時間
    constexpr int maxFrame = 180;

    m_AnimeFrame++;
    if (IsKeyPress(VK_SPACE))
    {
        Anime = false;
    }
    if (GamePad::GetInstance().IsPressed(GamePad::Button_A))
    {
        Anime = false;
    }
    if (Anime == true)
    {
        float t =
            static_cast<float>(m_AnimeFrame) / maxFrame;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        // 最初は加速、最後は減速
        float ease = t * t * (3.0f - 2.0f * t);

        // 360度回転
        float angle = (XM_PIDIV2 * 2) * ease;

        // ステージを中心とした円運動
        m_pos.x = stageCenter.x + cosf(angle) * radius;
        m_pos.y = stageCenter.y + cameraHeight;
        m_pos.z = stageCenter.z + sinf(angle) * radius;

        // 常にステージの中心を見る
        m_look = stageCenter;
    }
    // アニメーション終了
    if (m_AnimeFrame >= maxFrame)
    {
        Anime = false;
        Start = true;
    }
}

void AnimeCamera::SetPlayer(Player* player)
{
	m_pPlayer = player;
}

void AnimeCamera::SetEnemy(Enemy* enemy)
{
	m_pEnemy = enemy;
}

void AnimeCamera::StartAnime()
{
	m_AnimeFrame = 0;
	Anime = true;
}
