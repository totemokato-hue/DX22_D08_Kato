#include "CameraPlayer.h"
#include "Input.h"
#include<cmath>
CameraPlayer::CameraPlayer()
	: m_radXZ(0.0f), m_radius(7.0f), m_pPlayer(nullptr), height(4.0f), lookRadius(10.0f), lookHeight(0.5f), side(0.0f), m_pGamePad(nullptr)
{
}

CameraPlayer::~CameraPlayer()
{
}

void CameraPlayer::Update()
{
    int m_Shot = m_pPlayer->GetScene();
    if (!m_pPlayer)
        return;

    // プレイヤー位置を取得
    DirectX::XMFLOAT3 playerPos =
        m_pPlayer->GetPos();

    // カメラ専用の回転角度を更新
    const float speed = 0.03f;

    if (IsKeyPress(VK_LEFT))
    {
        m_radXZ -= speed;
    }

    if (IsKeyPress(VK_RIGHT))
    {
        m_radXZ += speed;
    }

    if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_LS))
    {
        m_radXZ -= speed;
    }

    if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_RS))
    {
        m_radXZ += speed;
    }


    // 360度で角度を循環
    m_radXZ = std::fmod(
        m_radXZ, DirectX::XM_2PI);

    // カメラが向く水平方向
    float dirX = sinf(m_radXZ);
    float dirZ = cosf(m_radXZ);

    // カメラから見た右方向
    float rightX = cosf(m_radXZ);
    float rightZ = -sinf(m_radXZ);
    // カメラ設定


    // カメラ設定
    float targetRadius = m_radius;
    float targetHeight = height;
    float targetLookHeight = lookHeight;
    float targetLookRadius = lookRadius;

    if (m_Shot == 1) //SHOT_ANGLE
    {
        targetRadius = 7.0f;
        targetHeight = 4.0f;
        targetLookHeight = 0.5f;
        targetLookRadius = 10.0f;
    }

    if (m_Shot == 2)//SHOT_POWER
    {
        targetRadius = 4.0f;
        targetHeight = 3.0f;
        targetLookHeight = 1.5f;
        targetLookRadius = 20.0f;
    }
    // 補間速度
    constexpr float fixedspeed = 0.1f;

    // 現在値から目標値へ徐々に近づける
    m_radius += (targetRadius - m_radius) * fixedspeed;

    height += (targetHeight - height) * fixedspeed;

    lookHeight +=
        (targetLookHeight - lookHeight) * fixedspeed;

    lookRadius +=
        (targetLookRadius - lookRadius) * fixedspeed;
    // カメラ位置
    // プレイヤーの後ろ、少し右、少し上
    m_pos.x =
        playerPos.x - dirX * m_radius
        + rightX * side;

    m_pos.y =
        playerPos.y + height;

    m_pos.z =
        playerPos.z - dirZ * m_radius
        + rightZ * side;

    // 注視点
    // プレイヤーを中心に円状に回転する
    m_look.x =
        playerPos.x + dirX * lookRadius;

    m_look.y =
        playerPos.y + lookHeight;

    m_look.z =
        playerPos.z + dirZ * lookRadius;

    // 上方向
    m_up = { 0.0f, 1.0f, 0.0f };

    if (IsKeyTrigger('A'))
    {

    }
    if (IsKeyTrigger('D'))
    {

    }

}

void CameraPlayer::SetPlayer(Player* player)
{
    m_pPlayer = player;
}

void CameraPlayer::SetGamePad(GamePad* pGamePad)
{
    m_pGamePad = pGamePad;
}