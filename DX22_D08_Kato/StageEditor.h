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

    // 配置プレビュー更新・描画
    void UpdatePreview(bool hasHit, const DirectX::XMFLOAT3& hitPos);
    void DrawPreview();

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

    // 複数ステージ管理（CSV）
    bool NewStage();
    bool LoadStage();
    bool SaveStageAs();
    bool DuplicateStage();
    bool IsDirty() const;
    const std::string& GetStageFileName() const { return m_fileName; }

    // タイトルバー更新
    void UpdateTitle();

    // 配置する種類を選択
    bool SelectType(int index);

    // 種類数取得
    int GetTypeCount() const
    {
        return static_cast<int>(m_types.size());
    }

    // 種類一覧取得
    const std::vector<std::string>& GetTypes() const
    {
        return m_types;
    }

    // 配置する種類の番号取得
    int GetSelectedType() const
    {
        return m_selectType;
    }

    // 配置済みオブジェクト一覧取得
    const std::vector<StageObjectData>& GetObjects() const
    {
        return m_objects;
    }

    // 選択中のオブジェクト番号取得
    int GetSelectedIndex() const
    {
        return HasSelected() ? m_selectedIndex : -1;
    }

    // 一覧からオブジェクトを選択
    bool SelectObjectByIndex(int index);

    // 選択中のTransformを一括変更（Undo対応）
    bool SetSelectedTransform(
        const DirectX::XMFLOAT3& pos,
        const DirectX::XMFLOAT3& rotate,
        const DirectX::XMFLOAT3& scale
    );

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
    // 保存・ステージ切り替えの共通処理
    bool SaveCurrentStage();
    bool ConfirmStageChange();
    void FinishStageChange(const std::string& fileName);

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

    // 配置プレビュー（実際のオブジェクト配列には登録しない）
    StageObject* m_pPreview = nullptr;
    int m_previewType = -1;
    float m_previewRotation = 0.0f;
    bool m_previewVisible = false;

    // 保存先
    std::string m_fileName;

    // 最後に保存・読み込みした配置情報（未保存判定用）
    std::vector<StageObjectData> m_savedObjects;

    // 状態表示
    std::string m_status;
};
