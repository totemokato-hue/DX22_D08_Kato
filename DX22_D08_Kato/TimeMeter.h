/**
* @file		TimeMeter.h
* @brief	タイムメータークラス宣言
* @author	伊奈　拓杜
* @date		2026/12/07 (月)
*
* @details	・
*
* @note		・
*
* @par		2026/12/07 (月) [伊奈]
*			・基本的な実装
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "Sprite.h"

//＝＝＝クラス宣言＝＝＝
/**
* @brief    タイムメーター
*/
class TimeMeter
{
public:
    //==================================================
    // コンストラクタ・デストラクタ
    //==================================================
    TimeMeter();
    ~TimeMeter();

    //==================================================
    // メンバー関数
    //==================================================
    void Init(float maxTime);
    void Update(float deltaTime);
    void Draw();

    void DrawEnemy();   // 敵の描画
    void DrawCitizen(); // 市民の描画

    void Start();
    void Reset();

    bool IsTimeUp() const;
    bool IsEnd() const;

    void SetTexture(Texture* tex); // テクスチャ設定

    float GetRatio() const;
    float GetRemainingTime() const;

private:
    //==================================================
    // 列挙型
    //==================================================
    // タイムメーターの状態
    enum class State
    {
        Wait,       // 開始待機
        Count,      // 時間計測中
        Attack,     // 攻撃演出中
        FadeOut,    // フェードアウト中
        End         // 終了
    };

    //==================================================
    // メンバー変数
    //==================================================
    State m_state;       // 現在の状態

    float m_maxTime;     // 制限時間
    float m_time;        // 経過時間
    float m_animTime;    // 演出の経過時間
    float m_ratio;       // ゲージの進行割合
    float m_alpha;       // 不透明度

    // 描画関連
    Texture* m_pTexture;          // 仮描画用の白色テクスチャ
    DirectX::XMFLOAT2 m_pos;      // ゲージの中心座標
    DirectX::XMFLOAT2 m_size;     // ゲージのサイズ

    // キャラクターの描画関連
    DirectX::XMFLOAT2 m_enemySize;   // 敵の描画サイズ
    DirectX::XMFLOAT2 m_citizenSize; // 市民の描画サイズ
};