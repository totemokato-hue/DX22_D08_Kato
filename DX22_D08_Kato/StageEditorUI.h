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

    // 数値入力中はカメラ・ステージのキー操作を停止
    bool IsKeyboardCaptured() const { return m_keyboardCaptured; }

    // マウス入力の同期
    void SyncInput()
    {
        m_gui.Update();
        CancelInspectorEdit();
        m_keyboardCaptured = false;
    }

private:
    // 一覧の表示位置を選択状態・個数に同期
    void SyncLists();

    // Inspector
    void CancelInspectorEdit();
    bool UpdateInspector();
    void DrawInspector();
    int m_editField = -1;
    int m_editObject = -1;
    bool m_keyboardCaptured = false;
    std::wstring m_inspectorStatus;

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

    // スクロール位置（行番号）
    int m_hierarchyFirst;
    int m_paletteFirst;

    // 前回の選択番号（選択変更時だけ自動スクロール）
    int m_lastSelectedIndex;
    int m_lastSelectedType;
};
