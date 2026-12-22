/**
* @file     StageEditorUI.h
* @brief    ステージエディターUI
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "GUI.h"

//＝＝＝前方宣言＝＝＝
class StageEditor;

//＝＝＝クラス宣言＝＝＝
class StageEditorUI
{
public:
    StageEditorUI();
    ~StageEditorUI();

    // 初期化
    bool Init(StageEditor* editor);

    // 更新
    void Update();

    // 描画
    void Draw();

    // GUI上にマウスがあるか
    bool IsMouseOnUI() const;

    // マウス入力の同期
    void SyncInput()
    {
        m_gui.Update();
    }

private:
    // GUI
    GUI m_gui;

    // ステージエディター
    StageEditor* m_pStageEditor;

    // パネル
    GUIRect m_toolbar;
    GUIRect m_hierarchy;
    GUIRect m_inspector;
    GUIRect m_palette;

    // ボタン
    GUIRect m_saveButton;
    GUIRect m_undoButton;
    GUIRect m_duplicateButton;
    GUIRect m_deleteButton;
};