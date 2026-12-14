/**
* @file     Wind.cpp
* @brief    風
* @author   伊奈拓杜
* @date     2026/12/14 (月)
*
* @details
*
* @note
*
* @par      2026/12/14 (月)
*           ・基本実装
*/

#include "Wind.h"

//==================================================
// コンストラクタ・デストラクタ
//==================================================

Wind::Wind()
    : m_speed(0.0f)
    , m_direction(NONE)
{
}

Wind::~Wind()
{
}

//==================================================
// 設定・情報取得
//==================================================

// 風速の設定
void Wind::SetSpeed(float speed)
{
    // 風速を0～30m/sに制限する
    if (speed < 0.0f)
        speed = 0.0f;

    if (speed > 30.0f)
        speed = 30.0f;

    m_speed = speed;
}

// 風向きの設定
void Wind::SetDirection(Direction direction)
{
    m_direction = direction;
}

// 風速の取得
float Wind::GetSpeed() const
{
    return m_speed;
}

// 風向きの取得
Wind::Direction Wind::GetDirection() const
{
    return static_cast<Direction>(m_direction);
}

// 風による加速度の取得
DirectX::XMFLOAT3 Wind::GetAcceleration() const
{
    return DirectX::XMFLOAT3(
        m_speed * m_direction * WIND_RATE,
        0.0f,
        0.0f
    );
}