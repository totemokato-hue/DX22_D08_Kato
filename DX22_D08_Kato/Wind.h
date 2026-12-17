/**
* @file     Wind.h
* @brief    風
* @author   伊奈拓杜
* @date     2026/12/14 (月)
* 
* @details
* 
* @note
*/

#pragma once

#include <DirectXMath.h>

class Wind
{
private:
    float m_speed;      // 風速
    int m_direction;    // 風向き

    // 風速を加速度に変換する倍率
    static constexpr float WIND_RATE = 0.02f;

public:
    //==================================================
    // 風向きの定義
    //==================================================
    enum Direction
    {
        LEFT = -1, // 右から左
        NONE = 0, // 無風
        RIGHT = 1  // 左から右
    };

    //==================================================
    // コンストラクタ・デストラクタ
    //==================================================
    Wind();
    ~Wind();

    //==================================================
    // 設定・情報取得
    //==================================================
    /**
     * @brief 風速を設定する。
     * @param speed 風速（m/s）
     */
    void SetSpeed(float speed);

    /**
     * @brief 風向きを設定する。
     * @param direction 風向き
     */
    void SetDirection(Direction direction);

    /**
     * @brief 現在の風速を取得する。
     * @return 風速（m/s）
     */
    float GetSpeed() const;

    /**
     * @brief 現在の風向きを取得する。
     * @return 風向き
     */
    Direction GetDirection() const;

    /**
     * @brief 風による加速度を取得する。
     * @return 風の加速度ベクトル
     */
    DirectX::XMFLOAT3 GetAcceleration() const;
};
