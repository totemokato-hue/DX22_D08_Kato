/**
* @file     StageEditorUI.cpp
* @brief    ステージエディターUI
*/

//＝＝＝インクルード＝＝＝
#include "StageEditorUI.h"
#include "StageEditor.h"
#include <string>

//＝＝＝パレット設定＝＝＝
namespace
{
    constexpr int PALETTE_COLUMNS = 6;
    constexpr int PALETTE_ROWS = 2;
    constexpr int PALETTE_CAPACITY = PALETTE_COLUMNS * PALETTE_ROWS;
    constexpr int HIERARCHY_ROWS = 22;

    // 上部ツールバーのステージ管理ボタン
    constexpr GUIRect NEW_STAGE_BUTTON{ 270, 5, 70, 30 };
    constexpr GUIRect LOAD_STAGE_BUTTON{ 350, 5, 70, 30 };
    constexpr GUIRect SAVE_AS_BUTTON{ 430, 5, 100, 30 };
    constexpr GUIRect COPY_STAGE_BUTTON{ 540, 5, 140, 30 };

    int GetPaletteRows(int count)
    {
        return (count + PALETTE_COLUMNS - 1) / PALETTE_COLUMNS;
    }

    // 描画とクリック判定で共通の座標を使用
    GUIRect GetPaletteButtonRect(const GUIRect& panel, int index)
    {
        constexpr float margin = 10.0f;
        constexpr float gap = 6.0f;
        constexpr float header = 30.0f;
        constexpr float scrollSpace = 24.0f;
        float width = (panel.width - margin * 2.0f - scrollSpace -
            gap * (PALETTE_COLUMNS - 1)) / PALETTE_COLUMNS;
        float height = (panel.height - header - margin * 2.0f -
            gap * (PALETTE_ROWS - 1)) / PALETTE_ROWS;

        return {
            panel.x + margin + (index % PALETTE_COLUMNS) * (width + gap),
            panel.y + header + margin + (index / PALETTE_COLUMNS) * (height + gap),
            width, height
        };
    }

    GUIRect GetHierarchyButtonRect(const GUIRect& panel, int row)
    {
        return { panel.x + 6.0f, panel.y + 60.0f + row * 28.0f,
            panel.width - 32.0f, 26.0f };
    }

    GUIRect GetHierarchyScrollRect(const GUIRect& panel)
    {
        return { panel.x + panel.width - 22.0f, panel.y + 60.0f,
            16.0f, HIERARCHY_ROWS * 28.0f };
    }

    GUIRect GetPaletteScrollRect(const GUIRect& panel)
    {
        return { panel.x + panel.width - 26.0f, panel.y + 40.0f,
            16.0f, panel.height - 50.0f };
    }

    // 選択された行が表示範囲外なら、その行まで移動
    void RevealRow(int row, int visible, int& first)
    {
        if (row < 0) return;
        if (row < first) first = row;
        else if (row >= first + visible) first = row - visible + 1;
    }

    // Inspectorの3グループ×3軸（入力と描画で共通）
    GUIRect GetInspectorFieldRect(const GUIRect& panel, int field)
    {
        return { panel.x + 36.0f, panel.y + 106.0f + (field / 3) * 125.0f
            + (field % 3) * 29.0f, panel.width - 48.0f, 26.0f };
    }

    GUIRect GetResetRect(const GUIRect& panel)
    {
        return { panel.x + 10.0f, panel.y + 510.0f, panel.width - 20.0f, 30.0f };
    }

    float& GetTransformValue(StageObjectData& data, int field)
    {
        auto& v = field < 3 ? data.pos : (field < 6 ? data.rotate : data.scale);
        switch (field % 3)
        {
        case 0: return v.x;
        case 1: return v.y;
        default: return v.z;
        }
    }

    // 現在の種類名はASCII文字列
    std::wstring ToWide(const std::string& text)
    {
        return std::wstring(text.begin(), text.end());
    }
}

//==================================================
// コンストラクタ
//==================================================
StageEditorUI::StageEditorUI()
    : m_pStageEditor(nullptr)
    , m_toolbar{ 0, 0, 1280, 40 }
    , m_hierarchy{ 0, 40, 200, 680 }
    , m_inspector{ 1040, 40, 240, 680 }
    , m_palette{ 200, 600, 840, 120 }
    , m_saveButton{ 10, 5, 120, 30 }
    , m_undoButton{ 140, 5, 120, 30 }
    , m_duplicateButton{ 1050, 630, 220, 30 }
    , m_deleteButton{ 1050, 670, 220, 30 }
    , m_hierarchyFirst(0)
    , m_paletteFirst(0)
    , m_lastSelectedIndex(-1)
    , m_lastSelectedType(-1)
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
    m_hierarchyFirst = 0;
    m_paletteFirst = 0;
    m_lastSelectedIndex = -1;
    m_lastSelectedType = -1;
    return m_gui.Init();
}

//==================================================
// 選択状態とスクロール位置の同期
//==================================================
void StageEditorUI::SyncLists()
{
    if (!m_pStageEditor) return;

    int selected = m_pStageEditor->GetSelectedIndex();
    int type = m_pStageEditor->GetSelectedType();
    int count = static_cast<int>(m_pStageEditor->GetObjects().size());
    int typeCount = m_pStageEditor->GetTypeCount();

    // 手動スクロールを妨げないよう、選択変更時だけ追従
    if (selected != m_lastSelectedIndex)
    {
        RevealRow(selected, HIERARCHY_ROWS, m_hierarchyFirst);
        m_inspectorStatus.clear();
    }
    if (type != m_lastSelectedType && type >= 0)
        RevealRow(type / PALETTE_COLUMNS, PALETTE_ROWS, m_paletteFirst);

    m_lastSelectedIndex = selected;
    m_lastSelectedType = type;
    m_hierarchyFirst = GUI::ClampScroll(m_hierarchyFirst, count, HIERARCHY_ROWS);
    m_paletteFirst = GUI::ClampScroll(m_paletteFirst,
        GetPaletteRows(typeCount), PALETTE_ROWS);
}

//==================================================
// 更新
//==================================================
void StageEditorUI::Update()
{
    m_gui.Update();
    m_keyboardCaptured = false;
    if (!m_pStageEditor) return;
    SyncLists();

    // 入力欄の操作を優先（確定・キャンセルのフレームもキーを捕捉）
    if (UpdateInspector()) return;

    // スクロールは移動中も可能（データは変更しない）
    int count = static_cast<int>(m_pStageEditor->GetObjects().size());
    int typeCount = m_pStageEditor->GetTypeCount();
    if (m_gui.UpdateScrollBar(GetHierarchyScrollRect(m_hierarchy),
        count, HIERARCHY_ROWS, m_hierarchyFirst)) return;
    if (m_gui.UpdateScrollBar(GetPaletteScrollRect(m_palette),
        GetPaletteRows(typeCount), PALETTE_ROWS, m_paletteFirst)) return;

    // 移動途中の編集操作は禁止
    if (m_pStageEditor->IsMoving()) return;

    // ステージ管理ダイアログを開いたフレームは通常のキー操作を止める
    if (m_gui.IsClicked(NEW_STAGE_BUTTON) || m_gui.IsClicked(LOAD_STAGE_BUTTON) ||
        m_gui.IsClicked(SAVE_AS_BUTTON) || m_gui.IsClicked(COPY_STAGE_BUTTON))
    {
        m_keyboardCaptured = true;
        bool changed = false;
        if (m_gui.IsClicked(NEW_STAGE_BUTTON))
            changed = m_pStageEditor->NewStage();
        else if (m_gui.IsClicked(LOAD_STAGE_BUTTON))
            changed = m_pStageEditor->LoadStage();
        else if (m_gui.IsClicked(SAVE_AS_BUTTON))
            changed = m_pStageEditor->SaveStageAs();
        else
            m_pStageEditor->DuplicateStage();

        if (changed)
        {
            CancelInspectorEdit();
            m_hierarchyFirst = 0;
            m_paletteFirst = 0;
            m_lastSelectedIndex = -1;
            m_lastSelectedType = -1;
        }
        // GUI::Updateはここで再実行しない（二重入力更新防止）
        return;
    }

    // 既存ボタン
    if (m_gui.IsClicked(m_saveButton))
        m_pStageEditor->Save();
    else if (m_gui.IsClicked(m_undoButton))
        m_pStageEditor->Undo();
    else if (m_gui.IsClicked(m_duplicateButton))
        m_pStageEditor->DuplicateSelected();
    else if (m_gui.IsClicked(m_deleteButton))
        m_pStageEditor->DeleteSelected();
    else
    {
        // Hierarchyのオブジェクト選択
        for (int row = 0; row < HIERARCHY_ROWS; ++row)
        {
            int index = m_hierarchyFirst + row;
            if (index >= count) break;
            if (m_gui.IsClicked(GetHierarchyButtonRect(m_hierarchy, row)))
            {
                m_pStageEditor->SelectObjectByIndex(index);
                return;
            }
        }

        // パレットの種類選択
        for (int slot = 0; slot < PALETTE_CAPACITY; ++slot)
        {
            int index = m_paletteFirst * PALETTE_COLUMNS + slot;
            if (index >= typeCount) break;
            if (m_gui.IsClicked(GetPaletteButtonRect(m_palette, slot)))
            {
                m_pStageEditor->SelectType(index);
                return;
            }
        }
    }
}

//==================================================
// 描画
//==================================================
void StageEditorUI::Draw()
{
    // 3D画面・キーボードでの編集結果を同じフレームで反映
    SyncLists();
    m_gui.BeginDraw();

    DirectX::XMFLOAT4 panelColor = { 0.13f, 0.15f, 0.18f, 1.0f };
    DirectX::XMFLOAT4 headerColor = { 0.23f, 0.25f, 0.28f, 1.0f };
    DirectX::XMFLOAT4 textColor = { 0.95f, 0.96f, 0.98f, 1.0f };
    DirectX::XMFLOAT4 subTextColor = { 0.60f, 0.65f, 0.70f, 1.0f };

    // Toolbar
    m_gui.DrawRect(m_toolbar, { 0.20f, 0.22f, 0.25f, 1.0f });
    m_gui.DrawButton(m_saveButton, L"Save CSV");
    m_gui.DrawButton(m_undoButton, L"Undo");
    m_gui.DrawButton(NEW_STAGE_BUTTON, L"New");
    m_gui.DrawButton(LOAD_STAGE_BUTTON, L"Load");
    m_gui.DrawButton(SAVE_AS_BUTTON, L"Save As");
    m_gui.DrawButton(COPY_STAGE_BUTTON, L"Duplicate Stage");
    if (m_pStageEditor)
    {
        const std::string& path = m_pStageEditor->GetStageFileName();
        std::string name = path.substr(path.find_last_of("/\\") + 1);
        // WindowsのANSIファイル名をワイド文字に変換
        int length = MultiByteToWideChar(CP_ACP, 0, name.c_str(), -1, nullptr, 0);
        std::wstring label;
        if (length > 0)
        {
            label.resize(length);
            MultiByteToWideChar(CP_ACP, 0, name.c_str(), -1, &label[0], length);
            label.resize(length - 1);
        }
        if (m_pStageEditor->IsDirty()) label += L" *";
        m_gui.DrawTextCenter(L"Stage: " + label, { 690, 0, 580, 40 }, textColor);
    }

    // Hierarchy
    m_gui.DrawRect(m_hierarchy, panelColor);
    m_gui.DrawRect({ 0, 40, 200, 30 }, headerColor);
    m_gui.DrawText(L"Hierarchy", 10, 43, textColor);
    if (m_pStageEditor)
    {
        const auto& objects = m_pStageEditor->GetObjects();
        int count = static_cast<int>(objects.size());
        int selected = m_pStageEditor->GetSelectedIndex();
        m_gui.DrawText(L"Objects: " + std::to_wstring(count), 8, 75, subTextColor);
        for (int row = 0; row < HIERARCHY_ROWS; ++row)
        {
            int index = m_hierarchyFirst + row;
            if (index >= count) break;
            std::wstring label = ToWide(objects[index].type) +
                L" [" + std::to_wstring(index) + L"]";
            m_gui.DrawButton(GetHierarchyButtonRect(m_hierarchy, row),
                label.c_str(), index == selected);
        }
        m_gui.DrawScrollBar(GetHierarchyScrollRect(m_hierarchy),
            count, HIERARCHY_ROWS, m_hierarchyFirst);
        if (count == 0)
            m_gui.DrawText(L"No objects", 8, 105, subTextColor);
    }

    // Inspector
    m_gui.DrawRect(m_inspector, panelColor);
    m_gui.DrawRect({ 1040, 40, 240, 30 }, headerColor);
    m_gui.DrawText(L"Inspector", 1050, 43, textColor);
    DrawInspector();
    m_gui.DrawButton(m_duplicateButton, L"Duplicate");
    m_gui.DrawButton(m_deleteButton, L"Delete");

    // Object Palette
    m_gui.DrawRect(m_palette, { 0.17f, 0.19f, 0.22f, 1.0f });
    m_gui.DrawRect({ 200, 600, 840, 30 }, headerColor);
    m_gui.DrawText(L"Object Palette", 210, 603, textColor);

    if (m_pStageEditor)
    {
        const auto& types = m_pStageEditor->GetTypes();
        int selected = m_pStageEditor->GetSelectedType();
        bool placeMode = m_pStageEditor->GetMode() == EditorMode::PLACE;

        // 現在の配置物とモードを表示
        if (selected >= 0 && selected < m_pStageEditor->GetTypeCount())
        {
            std::wstring status = L"Selected: " + ToWide(types[selected]);
            if (m_pStageEditor->IsMoving())
                status += L" | MOVE (Locked)";
            else
                status += placeMode ? L" | PLACE" : L" | SELECT";
            status += L" | " + std::to_wstring(m_pStageEditor->GetTypeCount()) + L" types";
            m_gui.DrawTextCenter(status, { 420, 600, 610, 30 }, textColor);
        }

        // 表示範囲内の種類選択ボタン
        int count = m_pStageEditor->GetTypeCount();
        for (int slot = 0; slot < PALETTE_CAPACITY; ++slot)
        {
            int index = m_paletteFirst * PALETTE_COLUMNS + slot;
            if (index >= count) break;
            std::wstring name = ToWide(types[index]);
            GUIRect rect = GetPaletteButtonRect(m_palette, slot);
            m_gui.DrawButton(rect, name.c_str(), placeMode && index == selected);
        }
        m_gui.DrawScrollBar(GetPaletteScrollRect(m_palette),
            GetPaletteRows(count), PALETTE_ROWS, m_paletteFirst);
    }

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

//==================================================
// Inspector入力キャンセル
//==================================================
void StageEditorUI::CancelInspectorEdit()
{
    m_gui.CancelNumberEdit();
    m_editField = -1;
    m_editObject = -1;
    m_inspectorStatus.clear();
}

//==================================================
// Inspector入力更新
//==================================================
bool StageEditorUI::UpdateInspector()
{
    int selected = m_pStageEditor->GetSelectedIndex();
    bool editable = selected >= 0 &&
        m_pStageEditor->GetMode() == EditorMode::SELECT && !m_pStageEditor->IsMoving();

    if (m_gui.IsNumberEditing())
    {
        // 数値確定・キャンセルのキーを3D操作へ渡さない
        m_keyboardCaptured = true;
        if (!editable || selected != m_editObject)
        {
            CancelInspectorEdit();
            return true;
        }

        if (m_gui.IsMouseTrigger() &&
            !m_gui.IsHover(GetInspectorFieldRect(m_inspector, m_editField)))
        {
            // 別の場所をクリックした場合は未確定値を破棄
            CancelInspectorEdit();
            m_inspectorStatus = L"Edit canceled";
            // 他の数値欄はこのフレームで選択できる。
            // それ以外の操作は次のクリックから受け付ける。
            for (int i = 0; i < 9; ++i)
            {
                if (m_gui.IsClicked(GetInspectorFieldRect(m_inspector, i)))
                {
                    auto data = m_pStageEditor->GetObjects()[selected];
                    m_editField = i;
                    m_editObject = selected;
                    m_gui.BeginNumberEdit(GetTransformValue(data, i));
                    m_inspectorStatus.clear();
                    break;
                }
            }
            return true;
        }

        float value = 0.0f;
        GUINumberResult result = m_gui.UpdateNumberEdit(value);
        if (result == GUINumberResult::COMMIT)
        {
            auto data = m_pStageEditor->GetObjects()[selected];
            GetTransformValue(data, m_editField) = value;
            int field = m_editField;
            CancelInspectorEdit();
            if (m_pStageEditor->SetSelectedTransform(data.pos, data.rotate, data.scale))
                m_inspectorStatus = L"Applied (Undo available)";
            else
                m_inspectorStatus = field >= 6 ? L"Scale: 0.05 - 20 / failed" : L"Apply failed";
        }
        else if (result == GUINumberResult::CANCEL)
        {
            CancelInspectorEdit();
            m_inspectorStatus = L"Edit canceled";
        }
        else if (result == GUINumberResult::INVALID)
            m_inspectorStatus = L"Invalid number";
        else
            m_inspectorStatus.clear();
        return true;
    }

    if (!editable) return false;

    for (int i = 0; i < 9; ++i)
    {
        if (m_gui.IsClicked(GetInspectorFieldRect(m_inspector, i)))
        {
            auto data = m_pStageEditor->GetObjects()[selected];
            m_editField = i;
            m_editObject = selected;
            m_gui.BeginNumberEdit(GetTransformValue(data, i));
            m_keyboardCaptured = true;
            m_inspectorStatus.clear();
            return true;
        }
    }

    if (m_gui.IsClicked(GetResetRect(m_inspector)))
    {
        m_keyboardCaptured = true;
        bool ok = m_pStageEditor->SetSelectedTransform(
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f });
        m_inspectorStatus = ok ? L"Transform reset" : L"Reset failed";
        return true;
    }
    return false;
}

//==================================================
// Inspector描画
//==================================================
void StageEditorUI::DrawInspector()
{
    if (!m_pStageEditor) return;
    int selected = m_pStageEditor->GetSelectedIndex();
    if (selected < 0 || m_pStageEditor->GetMode() != EditorMode::SELECT)
    {
        m_gui.DrawTextCenter(L"No object selected", { 1050, 82, 220, 30 });
        return;
    }

    auto data = m_pStageEditor->GetObjects()[selected];
    std::wstring name = ToWide(data.type) + L" [" + std::to_wstring(selected) + L"]";
    m_gui.DrawTextCenter(name, { 1050, 75, 220, 32 });
    const wchar_t* groups[] = { L"Position", L"Rotation (deg)", L"Scale" };
    const wchar_t* axes[] = { L"X", L"Y", L"Z" };
    const DirectX::XMFLOAT4 colors[] = {
        { 1.0f, 0.45f, 0.45f, 1.0f }, { 0.45f, 0.90f, 0.55f, 1.0f },
        { 0.45f, 0.70f, 1.0f, 1.0f }
    };
    for (int group = 0; group < 3; ++group)
    {
        m_gui.DrawText(groups[group], 1050.0f, 116.0f + group * 125.0f);
        for (int axis = 0; axis < 3; ++axis)
        {
            int field = group * 3 + axis;
            GUIRect rect = GetInspectorFieldRect(m_inspector, field);
            m_gui.DrawTextCenter(axes[axis], { 1050.0f, rect.y, 24.0f, rect.height }, colors[axis]);
            m_gui.DrawNumberField(rect, GetTransformValue(data, field),
                selected == m_editObject && field == m_editField);
        }
    }
    if (m_pStageEditor->IsMoving())
    {
        m_gui.DrawTextCenter(L"Moving - edit locked", { 1050, 550, 220, 30 });
        return;
    }
    m_gui.DrawButton(GetResetRect(m_inspector), L"Reset Transform");
    m_gui.DrawTextCenter(L"Enter: Apply / Esc: Cancel", { 1050, 583, 220, 20 });
    if (!m_inspectorStatus.empty())
        m_gui.DrawTextCenter(m_inspectorStatus, { 1050, 605, 220, 20 });
}
