/**
* @file     StageEditorUI.cpp
* @brief    ステージエディターUI
*/

//＝＝＝インクルード＝＝＝
#include "StageEditorUI.h"
#include "StageEditor.h"

//==================================================
// コンストラクタ
//==================================================
StageEditorUI::StageEditorUI()
    : m_pStageEditor(nullptr)

    // 上部パネル
    , m_toolbar{ 0, 0, 1280, 40 }

    // 左側パネル
    , m_hierarchy{ 0, 40, 200, 680 }

    // 右側パネル
    , m_inspector{ 1040, 40, 240, 680 }

    // 下部パネル
    , m_palette{ 200, 600, 840, 120 }

    // 保存ボタン
    , m_saveButton{ 10, 5, 120, 30 }

    // 取り消しボタン
    , m_undoButton{ 140, 5, 120, 30 }

    // 複製ボタン
    , m_duplicateButton{ 1050, 630, 220, 30 }

    // 削除ボタン
    , m_deleteButton{ 1050, 670, 220, 30 }
{
}

//==================================================
// デストラクタ
//==================================================
StageEditorUI::~StageEditorUI()
{
}

//==================================================
// 初期化
//==================================================
bool StageEditorUI::Init(StageEditor* editor)
{
    if (!editor)
        return false;

    m_pStageEditor = editor;

    return m_gui.Init();
}

//==================================================
// 更新
//==================================================
void StageEditorUI::Update()
{
    // マウス入力更新
    m_gui.Update();

    if (!m_pStageEditor)
        return;

    // 移動途中の編集操作は禁止
    if (m_pStageEditor->IsMoving())
        return;

    // 保存
    if (m_gui.IsClicked(m_saveButton))
    {
        m_pStageEditor->Save();
    }

    // 取り消し
    else if (m_gui.IsClicked(m_undoButton))
    {
        m_pStageEditor->Undo();
    }

    // 複製
    else if (
        m_gui.IsClicked(m_duplicateButton))
    {
        m_pStageEditor->DuplicateSelected();
    }

    // 削除
    else if (
        m_gui.IsClicked(m_deleteButton))
    {
        m_pStageEditor->DeleteSelected();
    }
}

//==================================================
// 描画
//==================================================
void StageEditorUI::Draw()
{
    m_gui.BeginDraw();

    // パネルの基本色
    DirectX::XMFLOAT4 panelColor =
    {
        0.13f, 0.15f, 0.18f, 1.0f
    };

    // 見出しの背景色
    DirectX::XMFLOAT4 headerColor =
    {
        0.23f, 0.25f, 0.28f, 1.0f
    };

    // 通常文字色
    DirectX::XMFLOAT4 textColor =
    {
        0.95f, 0.96f, 0.98f, 1.0f
    };

    // 補助文字色
    DirectX::XMFLOAT4 subTextColor =
    {
        0.60f, 0.65f, 0.70f, 1.0f
    };

    //==================================================
    // Toolbar
    //==================================================

    // 背景
    m_gui.DrawRect(
        m_toolbar,
        { 0.20f, 0.22f, 0.25f, 1.0f }
    );

    // 保存ボタン
    m_gui.DrawButton(
        m_saveButton,
        L"Save CSV"
    );

    // 取り消しボタン
    m_gui.DrawButton(
        m_undoButton,
        L"Undo"
    );

    // エディター名
    m_gui.DrawTextCenter(
        L"HEW Stage Editor",
        { 930, 0, 350, 40 },
        textColor
    );

    //==================================================
    // Hierarchy
    //==================================================

    // 背景
    m_gui.DrawRect(
        m_hierarchy,
        panelColor
    );

    // 見出し
    m_gui.DrawRect(
        { 0, 40, 200, 30 },
        headerColor
    );

    // 見出し文字
    m_gui.DrawText(
        L"Hierarchy",
        10,
        43,
        textColor
    );

    // 仮表示
    m_gui.DrawText(
        L"Stage Objects",
        10,
        80,
        subTextColor
    );

    //==================================================
    // Inspector
    //==================================================

    // 背景
    m_gui.DrawRect(
        m_inspector,
        panelColor
    );

    // 見出し
    m_gui.DrawRect(
        { 1040, 40, 240, 30 },
        headerColor
    );

    // 見出し文字
    m_gui.DrawText(
        L"Inspector",
        1050,
        43,
        textColor
    );

    // 仮表示
    m_gui.DrawText(
        L"Transform",
        1050,
        85,
        textColor
    );

    m_gui.DrawText(
        L"Position",
        1050,
        130,
        subTextColor
    );

    m_gui.DrawText(
        L"Rotation",
        1050,
        230,
        subTextColor
    );

    m_gui.DrawText(
        L"Scale",
        1050,
        330,
        subTextColor
    );

    // 複製ボタン
    m_gui.DrawButton(
        m_duplicateButton,
        L"Duplicate"
    );

    // 削除ボタン
    m_gui.DrawButton(
        m_deleteButton,
        L"Delete"
    );

    //==================================================
    // Object Palette
    //==================================================

    // 背景
    m_gui.DrawRect(
        m_palette,
        { 0.17f, 0.19f, 0.22f, 1.0f }
    );

    // 見出し
    m_gui.DrawRect(
        { 200, 600, 840, 30 },
        headerColor
    );

    // 見出し文字
    m_gui.DrawText(
        L"Object Palette",
        210,
        603,
        textColor
    );

    // 仮表示
    m_gui.DrawText(
        L"Object selection - Coming soon",
        210,
        650,
        subTextColor
    );

    //==================================================
    // GUI描画終了
    //==================================================
    m_gui.EndDraw();
}

//==================================================
// GUI上にマウスがあるか
//==================================================
bool StageEditorUI::IsMouseOnUI() const
{
    return
        m_gui.IsHover(m_toolbar) ||
        m_gui.IsHover(m_hierarchy) ||
        m_gui.IsHover(m_inspector) ||
        m_gui.IsHover(m_palette);
}