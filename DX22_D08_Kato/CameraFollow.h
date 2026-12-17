/**
* @file     CameraFollow.h
* @brief    CameraFollowクラス
* @author   伊奈拓杜
* @date     2026/11/20 (金)
* 
* @details  発射時にプレイヤーに追従する専用カメラ
* 
* @note     視点をいじりたい場合はCPPのコンストラクタでいじってください
* 
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "Camera.h"
#include "Player.h"
#include"HitStop.h"
//＝＝＝クラス宣言＝＝＝
class HitStop;
//* @brief    追従カメラ

class CameraFollow : public Camera
{
public:
    //==================================================
    // コンストラクタ・デストラクタ
    //==================================================
    CameraFollow();     // コンストラクタ
    ~CameraFollow();    // デストラクタ

    //==================================================
    // メンバー関数
    //==================================================
    /**
    * @brief    更新処理
    */
    void Update() override;

    /**
    * @brief    プレイヤーの設定
    * @param    Player* pPlayer - プレイヤー
    */
    void SetPlayer(Player* pPlayer);

    void SetHitStop(HitStop* pHitStop);
private:
    //==================================================
    // メンバー変数
    //==================================================
    DirectX::XMFLOAT3 m_direction;  // カメラの水平方向
    HitStop* m_pHitStop = nullptr;  // ヒットストップへの参照
    float m_distance;               // プレイヤーからの距離
    float m_height;                 // プレイヤーからの高さ
    float m_radXZ;                  //回転角度XZ
    float m_radY;                   //回転角度Y
    float radius;
    Player* m_pPlayer;              // プレイヤーのポインター
    bool m_isDown;                  // 下降が始まったか
    float m_descentStartY = 1.0f;   //下降開始時のプレイヤーの高さ
};
