/**
* @file		CameraFollow.cpp
* @brief	プレイヤーに追従するカメラ
* @author	伊奈拓杜
* @date		2026/11/20 (金)
* 
* @details
* 
* @note
*
* @par      2026/11/20 (金) [伊奈]
*           ・ファイル新規作成
*           ・基本実装
*/

//＝＝＝インクルード＝＝＝
#include "CameraFollow.h"

#include <cmath>
#include"Input.h"
#include "GamePad.h"
CameraFollow::CameraFollow()
    : m_pPlayer(nullptr)
    , m_distance(4.0f)
    , m_height(2.0f)
    , m_direction(0.0f, 0.0f, 1.0f)
    ,m_radXZ(0.0f)
    ,m_radY(0.0f)
    ,radius(0.0f)
    ,m_isDown(false)
{
}

CameraFollow::~CameraFollow()
{
}

void CameraFollow::SetPlayer(Player* pPlayer)
{
    m_pPlayer = pPlayer;
}

void CameraFollow::SetHitStop(HitStop* pHitStop)
{
    m_pHitStop = pHitStop;
}

void CameraFollow::Update()
{
    if (!m_pPlayer)
    {
        return;
    }
    // プレイヤーの位置と速度を取得
    DirectX::XMFLOAT3 pos = m_pPlayer->GetPos();
    DirectX::XMFLOAT3 velocity = m_pPlayer->GetVelocity();

    // 水平方向の移動速度を取得
    float length = sqrtf(
        velocity.x * velocity.x +
        velocity.z * velocity.z
    );

    bool Replay = m_pPlayer->GetReplay();
    switch (Replay)
    {

    case false:
        m_radXZ = 0.0f;  // 追加
        m_height = 2.0f;
        m_height = 2.0f;
        // 移動している場合のみ方向を更新
        if (length > 0.0001f)
        {
            m_direction.x = velocity.x / length;
            m_direction.y = 0.0f;
            m_direction.z = velocity.z / length;
        }
        // 発射前は通常の距離に戻す
        if (m_pPlayer->IsAiming())
        {
            m_isDown = false;
            m_distance = 4.0f;
        }
        if (m_pPlayer->IsFlying())
        {
            if (velocity.y > 0.0f)
            {
                m_isDown = false;
                m_distance = 7.0f;
            }
            // 下降を開始した瞬間
            if (velocity.y < 0.0f && !m_isDown)
            {
                m_isDown = true;
                m_descentStartY = pos.y;
                m_distance = 7.0f;
            }

            // 下降中だけズームする
            if (m_isDown)
            {
                constexpr float groundY = 1.0f;

                // 下降開始から着地までの高さ
                float totalHeight =
                    m_descentStartY - groundY;

                float t = 0.0f;

                if (totalHeight > 0.0001f)
                {
                    t = (m_descentStartY - pos.y)
                        / totalHeight;
                }

                // 0.0～1.0に制限
                if (t < 0.0f) t = 0.0f;
                if (t > 1.0f) t = 1.0f;

                // 滑らかにズーム
                float ease = t * t * (3.0f - 2.0f * t);

                m_distance = 7.0f - 3.0f * ease;

                // 着地したら距離4にする
                if (m_pPlayer->GetHit())
                {
                    m_distance = 4.0f;
                }
            }
            // プレイヤーの後ろにカメラを配置
            m_pos.x = pos.x - m_direction.x * m_distance;
            m_pos.y = pos.y + m_height;
            m_pos.z = pos.z - m_direction.z * m_distance;

            // プレイヤーを見る
            m_look = pos;

            
            // =========================================
            // ヒットストップ中のカメラシェイク
            // =========================================
            if (m_pHitStop &&
                m_pHitStop->IsHitStopActive())
            {
                // ヒットストップの進行度
                float t = m_pHitStop->GetProgress();

                // 時間経過とともに揺れを弱める
                float fade = 1.0f - t;

                // 揺れの強さ
                const float shakePower = 0.18f;

                float power = shakePower * fade;

                // 横方向・縦方向の揺れ
                float shakeX = sinf(t * 40.0f) * power;
                float shakeY = cosf(t * 53.0f) * power * 0.7f;

                // カメラから見た右方向
                float rightX = m_direction.z;
                float rightZ = -m_direction.x;

                // カメラ位置を揺らす
                m_pos.x += rightX * shakeX;
                m_pos.y += shakeY;
                m_pos.z += rightZ * shakeX;

                // 注視点も同じだけ移動させる
                m_look.x += rightX * shakeX;
                m_look.y += shakeY;
                m_look.z += rightZ * shakeX;
              
            }
        }
        break;
    case true:
        // 移動している場合のみ方向を更新
        if (length > 0.0001f)
        {
            m_direction.x = velocity.x / length;
            m_direction.y = 0.0f;
            m_direction.z = velocity.z / length;
        }
        // 発射前は通常の距離に戻す
        if (m_pPlayer->IsAiming())
        {
            m_isDown = false;
            m_distance = 4.0f;
        }
      
                
            m_distance = 14.0f;
            m_height = 10.0f;
       

           
            // カメラの回転速度
            const float rotateSpeed = 0.03f;

            // Aキーで左回転
            if (IsKeyPress('A'))
            {
                m_radXZ += rotateSpeed;
            }

            // Dキーで右回転
            if (IsKeyPress('D'))
            {
                m_radXZ -= rotateSpeed;
            }

            if (GamePad::GetInstance().IsPressed(GamePad::Button_LB))
            {
                m_radXZ += rotateSpeed;
            }
            if (GamePad::GetInstance().IsPressed(GamePad::Button_RB))
            {
                m_radXZ -= rotateSpeed;
            }

            // プレイヤーの進行方向の角度を取得
            float baseRad = atan2f(
                m_direction.x,
                m_direction.z
            );


          

            // 進行方向にカメラの回転角度を加える
            float rad = baseRad + m_radXZ;

            // カメラの座標を計算
            m_pos.x = pos.x - sinf(rad) * m_distance;
            m_pos.y = pos.y + m_height;
            m_pos.z = pos.z - cosf(rad) * m_distance;

            // プレイヤーを見る
            m_look = pos;
            // =========================================
            // ヒットストップ中のカメラシェイク
            // =========================================
            if (m_pHitStop &&
                m_pHitStop->IsHitStopActive())
            {
                // ヒットストップの進行度
                float t = m_pHitStop->GetProgress();

                // 時間経過とともに揺れを弱める
                float fade = 1.0f - t;

                // 揺れの強さ
                const float shakePower = 0.18f;

                float power = shakePower * fade;

                // 横方向・縦方向の揺れ
                float shakeX = sinf(t * 40.0f) * power;
                float shakeY = cosf(t * 53.0f) * power * 0.7f;

                // カメラから見た右方向
                float rightX = cosf(rad);
                float rightZ = -sinf(rad);

                // カメラ位置を揺らす
                m_pos.x += rightX * shakeX;
                m_pos.y += shakeY;
                m_pos.z += rightZ * shakeX;

                // 注視点も同じだけ移動させる
                m_look.x += rightX * shakeX;
                m_look.y += shakeY;
                m_look.z += rightZ * shakeX;
            }
        break;
    }
}