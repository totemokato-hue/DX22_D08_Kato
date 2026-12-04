#include "CameraPlayer.h"
#include "Input.h"
#include<cmath>
CameraPlayer::CameraPlayer()
	: m_radXZ(0.0f), m_radius(2.5f), m_pPlayer(nullptr), height(2.5f), lookRadius(10.0f), lookHeight(0.5f), side(0.0f), m_pGamePad(nullptr)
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


    if (m_Shot == 1) //SHOT_ANGLE
    {
        m_radius = 7.0f;
        lookHeight = 0.5f;
        height = 2.5;
        lookRadius = 10.0f;
    }

    if (m_Shot == 2)//SHOT_POWER
    {
        m_radius = 4.0f;
        lookHeight = 1.5f;
        height = 3.0f;
        lookRadius = 20.0f;
    }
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

}

void CameraPlayer::SetPlayer(Player* player)
{
    m_pPlayer = player;
}

void CameraPlayer::SetGamePad(GamePad* pGamePad)
{
    m_pGamePad = pGamePad;
}