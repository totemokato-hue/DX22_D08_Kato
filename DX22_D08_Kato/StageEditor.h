/**
* @file     StageEditor.h
* @brief    ステージ編集
* @author   伊奈拓杜
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "StageData.h"
#include <vector>
#include <string>

class StageManager;
class StageObject;

//＝＝＝クラス宣言＝＝＝
class StageEditor
{
public:
    // コンストラクタ・デストラクタ
    StageEditor();
    ~StageEditor();

    // 初期化
    bool Init(
        StageManager* manager,
        StageObject** objects,
        int maxObjects
    );

    // 更新処理
    void Update(
        bool mouseTrigger,
        bool hasHit,
        const DirectX::XMFLOAT3& hitPos
    );

    // オブジェクト配置
    bool Place(const DirectX::XMFLOAT3& pos);

    // 配置取り消し
    void Undo();

    // CSV保存
    void Save();

    // タイトルバー更新
    void UpdateTitle();

    // 高さ取得
    float GetHeightOffset() const
    {
        return m_heightOffset;
    }

private:
    // ステージ管理
    StageManager* m_pStageManager;

    // 既存のオブジェクト配列
    StageObject** m_pObjects;

    // 最大配置数
    int m_maxObjects;

    // 配置情報
    std::vector<StageObjectData> m_objects;

    // 配置履歴
    std::vector<int> m_history;

    // オブジェクトの種類
    std::vector<std::string> m_types;

    // 選択中の種類
    int m_selectType;

    // 回転角度
    float m_rotation;

    // 高さ補正
    float m_heightOffset;

    // 保存先
    std::string m_fileName;

    // 状態表示
    std::string m_status;
};