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

//＝＝＝列挙型＝＝＝
enum class EditorMode
{
    PLACE,      // 配置モード
    SELECT      // 選択モード
};

//＝＝＝クラス宣言＝＝＝
class StageEditor
{
public:
    StageEditor();
    ~StageEditor();

    // 初期化
    bool Init(
        StageManager* manager,
        StageObject** objects,
        int maxObjects
    );

    // 更新
    void Update(
        bool mouseTrigger,
        bool hasHit,
        const DirectX::XMFLOAT3& hitPos,
        const DirectX::XMFLOAT3& rayOrigin,
        const DirectX::XMFLOAT3& rayDirection
    );

    // 描画
    void Draw();

    // 配置
    bool Place(const DirectX::XMFLOAT3& pos);

    // 選択
    void Select(
        const DirectX::XMFLOAT3& origin,
        const DirectX::XMFLOAT3& direction
    );

    // 編集
    void DeleteSelected();
    void DuplicateSelected();
    void RotateSelected();
    void ScaleSelected(float value);
    void MoveSelected(const DirectX::XMFLOAT3& pos);

    // 移動キャンセル
    void CancelMove();

    // 取り消し
    void Undo();

    // 保存
    void Save();

    // タイトルバー更新
    void UpdateTitle();

    // 高さ補正取得
    float GetHeightOffset() const
    {
        return m_heightOffset;
    }

    // モード取得
    EditorMode GetMode() const
    {
        return m_mode;
    }

    // 移動中か
    bool IsMoving() const
    {
        return m_isMoving;
    }

private:
    // 選択状態確認
    bool HasSelected() const;

    // 履歴保存
    void PushHistory();

    // オブジェクト再生成
    bool RecreateObject(int index);

    // 全オブジェクト再構築
    bool RebuildObjects(
        const std::vector<StageObjectData>& data
    );

private:
    StageManager* m_pStageManager;
    StageObject** m_pObjects;

    int m_maxObjects;

    // 配置情報
    std::vector<StageObjectData> m_objects;

    // 編集履歴
    std::vector<
        std::vector<StageObjectData>
    > m_history;

    // オブジェクト種類
    std::vector<std::string> m_types;

    // 配置する種類
    int m_selectType;

    // 選択中のオブジェクト番号
    int m_selectedIndex;

    // 編集モード
    EditorMode m_mode;

    // 移動中フラグ
    bool m_isMoving;

    // 移動前の情報
    StageObjectData m_moveStartData;

    // 配置時の回転
    float m_rotation;

    // 高さ補正
    float m_heightOffset;

    // 保存先
    std::string m_fileName;

    // 状態表示
    std::string m_status;
};