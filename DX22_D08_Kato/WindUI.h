#pragma once

#include "Texture.h"
#include "Wind.h"

class WindUI
{
public:
    //==================================================
    // コンストラクタ・デストラクタ
    //==================================================
    WindUI();
    ~WindUI();

    //==================================================
    // 基本処理
    //==================================================
    /**
     * @brief 更新処理
     */
    void Update();

    /**
     * @brief 風UIの描画処理
     */
    void Draw();

    //==================================================
    // 設定
    //==================================================
    /**
     * @brief 参照する風クラスを設定する。
     * @param pWind 風クラスへのポインタ
     */
    void SetWind(const Wind* pWind);

private:
    Texture* m_pWindTex;   // 風UIのフレーム画像
    Texture* m_pWindArrow; // 風向きの矢印画像
    Texture* m_pNumberTex; //風量の数字
    Texture* m_pMetersSecond;//m/s画像
    Texture* m_pAnemometer_1;  //パワーの強さを表す強
    Texture* m_pAnemometer_2;  //パワーの強さを表す中
    Texture* m_pAnemometer_3;  //パワーの強さを表す弱
    const Wind* m_pWind = nullptr; // 風クラスへの参照
    int number;
    float alfha1;
    float alfha2;
    float alfha3;
};