/**
* @file     StageEditor.cpp
* @brief    ステージ編集
* @author   伊奈拓杜
*/

//＝＝＝インクルード＝＝＝
#include "StageEditor.h"
#include "StageManager.h"
#include "StageObject.h"
#include "DirectX.h"
#include "Input.h"
#include <cstdio>

// コンストラクタ
StageEditor::StageEditor()
    : m_pStageManager(nullptr)
    , m_pObjects(nullptr)
    , m_maxObjects(0)
    , m_selectType(0)
    , m_rotation(0.0f)
    , m_heightOffset(0.0f)
    , m_fileName("Assets/Stage/Stage1.csv")
    , m_status("Ready")
{
    // 配置可能なオブジェクト
    m_types =
    {
        "Wood",
        "Bush",
        "RedHouse",
        "WoodFence",
        "BlueCar",
        "RedCar",
        "BrokenBlueCar",
        "Paul",
        "UPaul",
        "Siso",
        "Suberidai"
    };
}

// デストラクタ
StageEditor::~StageEditor()
{
    // オブジェクトの解放は
    // SceneManeger側で行う
}

// 初期化
bool StageEditor::Init(
    StageManager* manager,
    StageObject** objects,
    int maxObjects)
{
    if (!manager || !objects || maxObjects <= 0)
        return false;

    const auto& data = manager->GetObjects();

    if (data.size() > static_cast<size_t>(maxObjects))
        return false;

    // CSVと実際の配列が一致しているか確認
    for (int i = 0; i < maxObjects; ++i)
    {
        bool expected =
            i < static_cast<int>(data.size());

        if ((objects[i] != nullptr) != expected)
            return false;
    }

    m_pStageManager = manager;
    m_pObjects = objects;
    m_maxObjects = maxObjects;

    // 現在のステージ情報を取得
    m_objects = manager->GetObjects();

    m_history.clear();

    return true;
}

// 更新処理
void StageEditor::Update(
    bool mouseTrigger,
    bool hasHit,
    const DirectX::XMFLOAT3& hitPos)
{
    if (!m_pStageManager || !m_pObjects)
        return;

    // ゲームウィンドウ確認
    DXGI_SWAP_CHAIN_DESC desc{};

    if (!GetSwapChain() ||
        FAILED(GetSwapChain()->GetDesc(&desc)))
    {
        return;
    }

    if (GetForegroundWindow() != desc.OutputWindow)
        return;

    bool ctrl = IsKeyPress(VK_CONTROL);

    // Ctrl + S : 保存
    if (ctrl && IsKeyTrigger('S'))
    {
        Save();
    }

    // Ctrl + Z : 取り消し
    if (ctrl && IsKeyTrigger('Z'))
    {
        Undo();
    }

    // 通常の編集操作
    if (!ctrl)
    {
        // 前のオブジェクト
        if (IsKeyTrigger('Z'))
        {
            --m_selectType;

            if (m_selectType < 0)
            {
                m_selectType =
                    static_cast<int>(m_types.size()) - 1;
            }
        }

        // 次のオブジェクト
        if (IsKeyTrigger('X'))
        {
            ++m_selectType;

            if (m_selectType >=
                static_cast<int>(m_types.size()))
            {
                m_selectType = 0;
            }
        }

        // 回転
        if (IsKeyTrigger('R'))
        {
            m_rotation += 90.0f;

            if (m_rotation >= 360.0f)
                m_rotation = 0.0f;
        }

        // 高さ調整
        if (IsKeyTrigger(VK_PRIOR))
            m_heightOffset += 0.1f;

        if (IsKeyTrigger(VK_NEXT))
            m_heightOffset -= 0.1f;

        // 高さ補正をリセット
        if (IsKeyTrigger(VK_HOME))
            m_heightOffset = 0.0f;

        // 左クリックで配置
        bool rightPressed =
            (GetAsyncKeyState(VK_RBUTTON)
                & 0x8000) != 0;

        if (mouseTrigger && hasHit && !rightPressed)
        {
            Place(hitPos);
        }
    }

    // 選択中の情報を表示
    UpdateTitle();
}

// オブジェクト配置
bool StageEditor::Place(
    const DirectX::XMFLOAT3& pos)
{
    if (!m_pStageManager || !m_pObjects)
        return false;

    // 配置数の確認
    if (m_objects.size() >=
        static_cast<size_t>(m_maxObjects))
    {
        m_status = "Object limit reached";
        return false;
    }

    // 配置先の番号
    int index =
        static_cast<int>(m_objects.size());

    if (m_pObjects[index] != nullptr)
    {
        m_status = "Invalid object slot";
        return false;
    }

    // 配置情報を作成
    StageObjectData data{};

    data.type = m_types[m_selectType];

    data.pos =
    {
        pos.x,
        pos.y + m_heightOffset,
        pos.z
    };

    data.scale =
    {
        1.0f,
        1.0f,
        1.0f
    };

    data.rotate =
    {
        0.0f,
        m_rotation,
        0.0f
    };

    // 既存のStageManagerで生成
    StageObject* object =
        m_pStageManager->CreateObject(data);

    if (!object)
    {
        m_status = "Create failed";
        return false;
    }

    // SceneManegerの配列へ登録
    m_pObjects[index] = object;

    // 配置情報を保存
    m_objects.push_back(data);

    // 取り消し用の履歴
    m_history.push_back(index);

    m_status = "Placed " + data.type;

    return true;
}

// 配置取り消し
void StageEditor::Undo()
{
    if (m_history.empty())
    {
        m_status = "Nothing to undo";
        return;
    }

    // 最後に配置した番号
    int index = m_history.back();

    // オブジェクト解放
    delete m_pObjects[index];

    m_pObjects[index] = nullptr;

    // 配置情報削除
    m_objects.pop_back();

    // 履歴削除
    m_history.pop_back();

    m_status = "Undo complete";
}

// CSV保存
void StageEditor::Save()
{
    if (!m_pStageManager)
        return;

    if (m_pStageManager->Save(
        m_fileName.c_str(), m_objects))
    {
        m_status = "CSV saved!";
    }
    else
    {
        m_status =
            "Save failed: " +
            m_pStageManager->GetError();
    }

    OutputDebugStringA(m_status.c_str());
    OutputDebugStringA("\n");
}

// タイトルバー更新
void StageEditor::UpdateTitle()
{
    if (!GetSwapChain())
        return;

    DXGI_SWAP_CHAIN_DESC desc{};

    if (FAILED(GetSwapChain()->GetDesc(&desc)))
        return;

    char text[512];

    sprintf_s(
        text,
        "HEW Stage Editor | Type: %s | "
        "Rot: %.0f | Height: %.1f | "
        "Objects: %d/%d | %s",

        m_types[m_selectType].c_str(),
        m_rotation,
        m_heightOffset,
        static_cast<int>(m_objects.size()),
        m_maxObjects,
        m_status.c_str()
    );

    SetWindowTextA(desc.OutputWindow, text);
}