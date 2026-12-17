//TopCamera.h
#include "TopCamera.h"
#include <vector>
#include <algorithm>
#include <cmath>


TopCamera::TopCamera()
    :m_Point(nullptr), m_pPlayer(nullptr), m_pathDistance(0.0f), m_fixedY(10.0f), m_currentSpeed(0.0f)
    , m_acceleration(0.01f)
    , m_maxSpeed(1.0f)
    , m_previousDirection(0)
	, m_pGamePad(nullptr)
    ,m_moveSE{}
    ,m_currentTime(0.0f)    
    ,m_prevTime(0.0f)
    ,m_deltaTime(0.0f)
{

}

TopCamera::~TopCamera()
{
}


void TopCamera::Update()
{
    using namespace DirectX;

    // Playerが登録されていない場合
    if (m_pPlayer == nullptr)
    {
        return;
    }


    m_prevTime = m_currentTime;
    m_currentTime = timeGetTime();
    m_deltaTime = (m_currentTime - m_prevTime) / 1000;

    //----------------------------------
    // 1. 最大予測線の軌道を取得
    //----------------------------------

    const std::vector<XMFLOAT3> points =
        m_pPlayer->GetCameraPredictionPoints();

    // 軌道が取得できない場合
    if (points.size() < 2)
    {
        XMFLOAT3 playerPos = m_pPlayer->GetPos();

        m_pos.x = playerPos.x;
        m_pos.y = m_fixedY;
        m_pos.z = playerPos.z;

        m_look.x = playerPos.x;
        m_look.y = playerPos.y;
        m_look.z = playerPos.z + 2.0f;

        m_pathDistance = 0.0f;
        return;
    }

    //----------------------------------
    // 2. XZ平面上での累積距離を計算
    //----------------------------------

    std::vector<float> distances(
        points.size(), 0.0f
    );

    for (std::size_t i = 1; i < points.size(); ++i)
    {
        float dx = points[i].x - points[i - 1].x;
        float dz = points[i].z - points[i - 1].z;

        // XZ平面上の2点間の距離
        float length = sqrtf(
            dx * dx + dz * dz
        );

        // 始点からの累積距離
        distances[i] = distances[i - 1] + length;
    }

    // 軌道全体の長さ
    float totalLength = distances.back();

    //----------------------------------
    // 3. W/Sキーによる移動
    //----------------------------------

    float input = 0.0f;

    // 前進
    if (IsKeyTrigger(VK_UP) && !IsKeyPress(VK_DOWN))
    {
        input += 1.0f;

        m_moveSE = SoundManager::GetInstance().StartPressHoldSE("Main", 10, 11, 12);
    }
    else if (IsKeyPress(VK_UP) && IsKeyRelease(VK_DOWN))
    {
        m_moveSE = SoundManager::GetInstance().StartPressHoldSE("Main", 10, 11, 12);
    }
    else if (IsKeyPress(VK_UP) && !IsKeyPress(VK_DOWN))
    {
        input += 1.0f;

        SoundManager::GetInstance().UpdatePressHoldSE(m_moveSE, m_deltaTime);
    }
    else if (IsKeyRelease(VK_UP) && !IsKeyPress(VK_DOWN))
    {
        SoundManager::GetInstance().StopPressHoldSE(m_moveSE);
    }

    // 後退
    if (IsKeyTrigger(VK_DOWN) && !IsKeyPress(VK_UP))
    {
        input -= 1.0;

        m_moveSE = SoundManager::GetInstance().StartPressHoldSE("Main", 10, 11, 12);
    }
    else if (IsKeyPress(VK_DOWN) && IsKeyRelease(VK_UP))
    {
        m_moveSE = SoundManager::GetInstance().StartPressHoldSE("Main", 10, 11, 12);
    }
    else if (IsKeyPress(VK_DOWN) && !IsKeyPress(VK_UP))
    {
        input -= 1.0f;

        SoundManager::GetInstance().UpdatePressHoldSE(m_moveSE, m_deltaTime);
    }
    else if (IsKeyRelease(VK_DOWN) && !IsKeyPress(VK_UP))
    {
        SoundManager::GetInstance().StopPressHoldSE(m_moveSE);
    }

    //両方押されている場合はSEを止める
    if (IsKeyPress(VK_DOWN) && IsKeyPress(VK_UP))
    {
        SoundManager::GetInstance().StopPressHoldSE(m_moveSE);
    }


    if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_LS))
    {
        input -= 1.0f;
    }

    if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_RS))
    {
        input += 1.0f;
	}

    // キーを離した場合
    if (input == 0)
    {
        // 移動速度を即座に0にする
        m_currentSpeed = 0.0f;
        m_previousDirection = 0;
    }
    else
    {
        // 移動方向が切り替わった場合
        if (input != m_previousDirection)
        {
            // 速度をリセット
            m_currentSpeed = 0.0f;
        }
        
        // 加速
        m_currentSpeed += m_acceleration;

        // 最高速度で制限
        if (m_currentSpeed > m_maxSpeed)
        {
            m_currentSpeed = m_maxSpeed;
        }

        // 軌道上の移動距離を更新
        m_pathDistance += input * m_currentSpeed;

        // 現在の移動方向を保存
        m_previousDirection = input;
    }

    //----------------------------------
    // 4. 移動範囲の制限
    //----------------------------------

    // 始点より前には進まない
    if (m_pathDistance < -5.0f)
    {
        m_pathDistance = -5.0f;
        SoundManager::GetInstance().StopPressHoldSE(m_moveSE);

    }

    // 終点より先には進まない
    if (m_pathDistance > totalLength)
    {
        m_pathDistance = totalLength;
        SoundManager::GetInstance().StopPressHoldSE(m_moveSE);

    }

    //----------------------------------
    // 5. 指定距離の軌道座標を取得
    //----------------------------------

    auto Sample = [&](float distance) -> XMFLOAT3
        {
            // 始点
            if (distance < 0.0f)
            {
                // 最初の水平方向に進んでいる区間を探す
                std::size_t next = 1;

                while (next < points.size() &&
                    distances[next] < 0.0001f)
                {
                    ++next;
                }

                if (next >= points.size())
                {
                    return points.front();
                }

                // 予測線の開始方向を逆向きに延長
                float t = distance / distances[next];

                XMFLOAT3 result;

                result.x = points.front().x +
                    (points[next].x - points.front().x) * t;

                result.y = points.front().y;

                result.z = points.front().z +
                    (points[next].z - points.front().z) * t;

                return result;
            }
            // 開始地点
            if (distance == 0.0f)
            {
                return points.front();
            }
            // 終点
            if (distance >= totalLength)
            {
                return points.back();
            }

            // 指定距離に対応する区間を探す
            auto it = std::lower_bound(
                distances.begin() + 1,
                distances.end(),
                distance
            );

            std::size_t next =
                static_cast<std::size_t>(
                    it - distances.begin()
                    );

            std::size_t prev = next - 1;

            // 区間の長さ
            float segmentLength =
                distances[next] - distances[prev];

            if (segmentLength < 0.000001f)
            {
                return points[next];
            }

            // 区間内の進行割合
            float t =
                (distance - distances[prev])
                / segmentLength;

            XMFLOAT3 result;

            // 線形補間
            result.x = points[prev].x +
                (points[next].x - points[prev].x) * t;

            result.y = points[prev].y +
                (points[next].y - points[prev].y) * t;

            result.z = points[prev].z +
                (points[next].z - points[prev].z) * t;

            return result;
        };

    //----------------------------------
    // 6. カメラの位置を更新
    //----------------------------------

    XMFLOAT3 current = Sample(m_pathDistance);

    // X・Zは予測軌道上
    m_pos.x = current.x;
    m_pos.z = current.z;

    // Yは常に固定
    m_pos.y = m_fixedY;

    //----------------------------------
    // 7. カメラの向きを計算
    //----------------------------------

    // 少し先の軌道を見る
    constexpr float lookAhead = 2.0f;

    float aheadDistance = std::min(
        m_pathDistance + lookAhead,
        totalLength
    );

    XMFLOAT3 ahead = Sample(aheadDistance);

    // 進行方向
    float dirX = ahead.x - current.x;
    float dirZ = ahead.z - current.z;

    float dirLength = sqrtf(
        dirX * dirX + dirZ * dirZ
    );

    //----------------------------------
    // 終点に到達した場合
    //----------------------------------

    if (dirLength < 0.0001f)
    {
        // 少し前の位置を取得する
        float backDistance = std::max(
            0.0f,
            m_pathDistance - lookAhead
        );

        XMFLOAT3 back = Sample(backDistance);

        dirX = current.x - back.x;
        dirZ = current.z - back.z;

        dirLength = sqrtf(
            dirX * dirX + dirZ * dirZ
        );
    }

    //----------------------------------
    // 8. 注視点を決定
    //----------------------------------

    if (dirLength > 0.0001f)
    {
        // 方向を正規化
        dirX /= dirLength;
        dirZ /= dirLength;

        m_look.x =
            current.x + dirX * lookAhead;

        m_look.z =
            current.z + dirZ * lookAhead;
    }
    else
    {
        // XZ方向に移動しない軌道
        m_look.x = current.x;
        m_look.z = current.z + lookAhead;
    }

    // カメラの見下ろす角度（度）
    static float cameraAngle = 37.0f;
    // カメラの見下ろす角度（度）
    if (IsKeyPress('K'))
    {
        cameraAngle += 1;

    }
    if (IsKeyPress('I'))
    {
        cameraAngle -= 1;
    }

    //下限補正
    if (cameraAngle < 30)
    {
        cameraAngle = 30;
    }
    //上限補正
    if (cameraAngle > 60)
    {
        cameraAngle = 60;
    }

    // 角度から注視点のY座標を計算
    m_look.y = m_pos.y -
        tanf(DirectX::XMConvertToRadians(cameraAngle)) * lookAhead;
}
void TopCamera::SetForcus(ForcusPoint* point)
{
    m_Point = point;
}

void TopCamera::SetPlayer(Player* player)
{
    m_pPlayer = player;
}


void TopCamera::RestPathPosition()
{
    m_pathDistance = 0.0f;
}

void TopCamera::SetGamePad(GamePad* pGamePad)
{
    m_pGamePad = pGamePad;
}
