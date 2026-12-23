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
#include "Geometory.h"

#include <DirectXCollision.h>
#include <cstdio>
#include <cmath>
#include <limits>
#include <memory>
#include <utility>
#include <commdlg.h>

#pragma comment(lib, "comdlg32.lib")

//==================================================
// コンストラクタ
//==================================================
StageEditor::StageEditor()
    : m_pStageManager(nullptr)
    , m_pObjects(nullptr)
    , m_maxObjects(0)
    , m_selectType(0)
    , m_selectedIndex(-1)
    , m_mode(EditorMode::PLACE)
    , m_isMoving(false)
    , m_moveStartData{}
    , m_rotation(0.0f)
    , m_heightOffset(0.0f)
    , m_fileName("Assets/Stage/Stage1.csv")
    , m_status("Ready")
{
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

//==================================================
// デストラクタ
//==================================================
StageEditor::~StageEditor()
{
    // プレビューだけはStageEditorが所有する
    delete m_pPreview;
    m_pPreview = nullptr;

    // 実際のオブジェクトの解放はSceneManeger側で行う
}

//==================================================
// 初期化
//==================================================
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

    // CSVとオブジェクト配列の一致確認
    for (int i = 0; i < maxObjects; ++i)
    {
        bool expected =
            i < static_cast<int>(data.size());

        if ((objects[i] != nullptr) != expected)
            return false;
    }

    delete m_pPreview;
    m_pPreview = nullptr;
    m_previewType = -1;
    m_previewVisible = false;

    m_pStageManager = manager;
    m_pObjects = objects;
    m_maxObjects = maxObjects;

    m_objects = data;
    m_savedObjects = data;
    m_history.clear();

    m_selectedIndex = -1;
    m_mode = EditorMode::PLACE;
    m_isMoving = false;

    return true;
}

//==================================================
// 更新
//==================================================
void StageEditor::Update(
    bool mouseTrigger,
    bool hasHit,
    const DirectX::XMFLOAT3& hitPos,
    const DirectX::XMFLOAT3& rayOrigin,
    const DirectX::XMFLOAT3& rayDirection)
{
    if (!m_pStageManager || !m_pObjects)
        return;

    // ゲームウィンドウ確認
    DXGI_SWAP_CHAIN_DESC desc{};

    if (!GetSwapChain() ||
        FAILED(GetSwapChain()->GetDesc(&desc)))
        return;

    if (GetForegroundWindow() != desc.OutputWindow)
        return;

    bool ctrl = IsKeyPress(VK_CONTROL);
    bool shift = IsKeyPress(VK_SHIFT);

    bool rightPressed =
        (GetAsyncKeyState(VK_RBUTTON)
            & 0x8000) != 0;

    //==================================================
    // 共通操作
    //==================================================

    // 移動キャンセル・選択解除
    if (IsKeyTrigger(VK_ESCAPE))
    {
        if (m_isMoving)
        {
            CancelMove();
        }
        else
        {
            m_selectedIndex = -1;
            m_status = "Deselected";
        }

        UpdateTitle();
        return;
    }

    // モード切り替え
    if (IsKeyTrigger(VK_TAB))
    {
        CancelMove();

        if (m_mode == EditorMode::PLACE)
        {
            m_mode = EditorMode::SELECT;
            m_status = "Select mode";
        }
        else
        {
            m_mode = EditorMode::PLACE;
            m_selectedIndex = -1;
            m_status = "Place mode";
        }

        m_heightOffset = 0.0f;

        UpdateTitle();
        return;
    }

    // Ctrl操作
    if (ctrl)
    {
        if (IsKeyTrigger('S'))
        {
            if (!m_isMoving)
                Save();
            else
                m_status = "Finish moving first";
        }

        if (IsKeyTrigger('Z'))
        {
            if (m_isMoving)
                CancelMove();
            else
                Undo();
        }

        if (IsKeyTrigger('D') &&
            m_mode == EditorMode::SELECT &&
            !m_isMoving)
        {
            DuplicateSelected();
        }

        UpdateTitle();
        return;
    }

    //==================================================
    // 配置モード
    //==================================================
    if (m_mode == EditorMode::PLACE)
    {
        // 前の種類
        if (IsKeyTrigger('Z'))
        {
            --m_selectType;

            if (m_selectType < 0)
            {
                m_selectType =
                    static_cast<int>(m_types.size()) - 1;
            }
        }

        // 次の種類
        if (IsKeyTrigger('X'))
        {
            ++m_selectType;

            if (m_selectType >=
                static_cast<int>(m_types.size()))
            {
                m_selectType = 0;
            }
        }

        // 配置角度変更
        if (IsKeyTrigger('R'))
        {
            m_rotation += 90.0f;

            if (m_rotation >= 360.0f)
                m_rotation = 0.0f;
        }

        // 高さ補正
        if (IsKeyTrigger(VK_PRIOR))
            m_heightOffset += 0.1f;

        if (IsKeyTrigger(VK_NEXT))
            m_heightOffset -= 0.1f;

        if (IsKeyTrigger(VK_HOME))
            m_heightOffset = 0.0f;

        // 新規配置
        if (mouseTrigger && hasHit && !rightPressed)
        {
            Place(hitPos);
        }
    }

    //==================================================
    // 選択モード
    //==================================================
    else
    {
        // 移動中
        if (m_isMoving)
        {
            if (IsKeyTrigger(VK_PRIOR))
                m_heightOffset += 0.1f;

            if (IsKeyTrigger(VK_NEXT))
                m_heightOffset -= 0.1f;

            // 地形に追従
            if (hasHit && !rightPressed)
            {
                MoveSelected(hitPos);
            }

            // 移動確定
            if (IsKeyTrigger('G') &&
                hasHit && !rightPressed)
            {
                m_isMoving = false;
                m_status = "Move complete";
            }
        }
        else
        {
            // オブジェクト選択
            if (mouseTrigger && !rightPressed)
            {
                Select(rayOrigin, rayDirection);
            }

            if (HasSelected())
            {
                // 移動開始
                if (IsKeyTrigger('G'))
                {
                    PushHistory();

                    m_moveStartData =
                        m_objects[m_selectedIndex];

                    m_heightOffset = 0.0f;
                    m_isMoving = true;
                    m_status = "Moving";
                }
                // 回転
                else if (IsKeyTrigger('R'))
                {
                    RotateSelected();
                }
                // 拡大・縮小
                else if (IsKeyTrigger('T'))
                {
                    ScaleSelected(
                        shift ? 0.9f : 1.1f
                    );
                }
                // 削除
                else if (IsKeyTrigger(VK_DELETE))
                {
                    DeleteSelected();
                }
                // 高さを上げる
                else if (IsKeyTrigger(VK_PRIOR))
                {
                    PushHistory();

                    auto& data =
                        m_objects[m_selectedIndex];

                    data.pos.y += 0.1f;

                    m_pObjects[m_selectedIndex]->SetPos(
                        data.pos.x,
                        data.pos.y,
                        data.pos.z
                    );

                    m_status = "Height changed";
                }
                // 高さを下げる
                else if (IsKeyTrigger(VK_NEXT))
                {
                    PushHistory();

                    auto& data =
                        m_objects[m_selectedIndex];

                    data.pos.y -= 0.1f;

                    m_pObjects[m_selectedIndex]->SetPos(
                        data.pos.x,
                        data.pos.y,
                        data.pos.z
                    );

                    m_status = "Height changed";
                }
            }
        }
    }

    UpdateTitle();
}

//==================================================
// 選択状態確認
//==================================================
bool StageEditor::HasSelected() const
{
    return
        m_pObjects != nullptr &&
        m_selectedIndex >= 0 &&
        m_selectedIndex <
        static_cast<int>(m_objects.size()) &&
        m_pObjects[m_selectedIndex] != nullptr;
}

//==================================================
// 履歴保存
//==================================================
void StageEditor::PushHistory()
{
    m_history.push_back(m_objects);
}

//==================================================
// オブジェクト配置
//==================================================
bool StageEditor::Place(
    const DirectX::XMFLOAT3& pos)
{
    if (!m_pStageManager || !m_pObjects)
        return false;

    if (m_objects.size() >=
        static_cast<size_t>(m_maxObjects))
    {
        m_status = "Object limit reached";
        return false;
    }

    int index =
        static_cast<int>(m_objects.size());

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
        1.0f, 1.0f, 1.0f
    };

    data.rotate =
    {
        0.0f, m_rotation, 0.0f
    };

    StageObject* object =
        m_pStageManager->CreateObject(data);

    if (!object)
    {
        m_status = "Create failed";
        return false;
    }

    PushHistory();

    m_pObjects[index] = object;
    m_objects.push_back(data);

    m_status = "Placed " + data.type;

    return true;
}

//==================================================
// オブジェクト選択
//==================================================
void StageEditor::Select(
    const DirectX::XMFLOAT3& origin,
    const DirectX::XMFLOAT3& direction)
{
    using namespace DirectX;

    XMVECTOR rayOrigin =
        XMLoadFloat3(&origin);

    XMVECTOR rayDirection =
        XMLoadFloat3(&direction);

    m_selectedIndex = -1;

    // 無効なレイを除外
    float length =
        XMVectorGetX(
            XMVector3Length(rayDirection)
        );

    if (!std::isfinite(length) ||
        length <= 0.00001f)
    {
        m_status = "Invalid ray";
        return;
    }

    rayDirection =
        XMVector3Normalize(rayDirection);

    float nearest =
        (std::numeric_limits<float>::max)();

    for (int i = 0;
        i < static_cast<int>(m_objects.size());
        ++i)
    {
        if (!m_pObjects[i])
            continue;

        const auto& collision =
            m_pObjects[i]->GetCollisionBox();

        // 当たり判定をBoundingBoxに変換
        BoundingBox box;

        box.Center = collision.center;

        box.Extents =
        {
            std::fabs(collision.size.x) * 0.5f,
            std::fabs(collision.size.y) * 0.5f,
            std::fabs(collision.size.z) * 0.5f
        };

        float distance = 0.0f;

        // レイと当たり判定の交差
        if (box.Intersects(
            rayOrigin,
            rayDirection,
            distance))
        {
            // 最も手前にあるものを選択
            if (distance >= 0.0f &&
                distance < nearest)
            {
                nearest = distance;
                m_selectedIndex = i;
            }
        }
    }

    if (HasSelected())
    {
        m_status =
            "Selected " +
            m_objects[m_selectedIndex].type;
    }
    else
    {
        m_status = "No selection";
    }
}

//==================================================
// 選択中のオブジェクトを移動
//==================================================
void StageEditor::MoveSelected(
    const DirectX::XMFLOAT3& pos)
{
    if (!HasSelected())
        return;

    auto& data =
        m_objects[m_selectedIndex];

    data.pos =
    {
        pos.x,
        pos.y + m_heightOffset,
        pos.z
    };

    // 移動時はモデルを再生成しない
    m_pObjects[m_selectedIndex]->SetPos(
        data.pos.x,
        data.pos.y,
        data.pos.z
    );
}

//==================================================
// 移動キャンセル
//==================================================
void StageEditor::CancelMove()
{
    if (!m_isMoving)
        return;

    if (HasSelected())
    {
        m_objects[m_selectedIndex] =
            m_moveStartData;

        const auto& pos =
            m_moveStartData.pos;

        m_pObjects[m_selectedIndex]->SetPos(
            pos.x,
            pos.y,
            pos.z
        );
    }

    if (!m_history.empty())
        m_history.pop_back();

    m_isMoving = false;
    m_status = "Move cancelled";
}

//==================================================
// オブジェクト再生成
//==================================================
bool StageEditor::RecreateObject(int index)
{
    if (index < 0 ||
        index >= static_cast<int>(m_objects.size()))
        return false;

    StageObject* object =
        m_pStageManager->CreateObject(
            m_objects[index]
        );

    if (!object)
    {
        m_status = "Recreate failed";
        return false;
    }

    // 生成成功後に古いモデルを解放
    delete m_pObjects[index];

    m_pObjects[index] = object;

    return true;
}

//==================================================
// 回転
//==================================================
void StageEditor::RotateSelected()
{
    if (!HasSelected())
        return;

    PushHistory();

    auto& data =
        m_objects[m_selectedIndex];

    data.rotate.y += 90.0f;

    if (data.rotate.y >= 360.0f)
        data.rotate.y -= 360.0f;

    if (!RecreateObject(m_selectedIndex))
    {
        m_objects = m_history.back();
        m_history.pop_back();
        return;
    }

    m_status = "Rotated";
}

//==================================================
// 拡大・縮小
//==================================================
void StageEditor::ScaleSelected(float value)
{
    if (!HasSelected())
        return;

    PushHistory();

    auto& scale =
        m_objects[m_selectedIndex].scale;

    scale.x *= value;
    scale.y *= value;
    scale.z *= value;

    // 拡大率制限
    if (scale.x < 0.05f) scale.x = 0.05f;
    if (scale.y < 0.05f) scale.y = 0.05f;
    if (scale.z < 0.05f) scale.z = 0.05f;

    if (scale.x > 20.0f) scale.x = 20.0f;
    if (scale.y > 20.0f) scale.y = 20.0f;
    if (scale.z > 20.0f) scale.z = 20.0f;

    if (!RecreateObject(m_selectedIndex))
    {
        m_objects = m_history.back();
        m_history.pop_back();
        return;
    }

    m_status = "Scaled";
}

//==================================================
// オブジェクト削除
//==================================================
void StageEditor::DeleteSelected()
{
    if (!HasSelected())
        return;

    PushHistory();

    int index = m_selectedIndex;

    delete m_pObjects[index];

    // 後ろのオブジェクトを前に詰める
    for (int i = index;
        i < static_cast<int>(m_objects.size()) - 1;
        ++i)
    {
        m_pObjects[i] =
            m_pObjects[i + 1];
    }

    // 最後のポインタを初期化
    m_pObjects[m_objects.size() - 1] = nullptr;

    // 配置情報削除
    m_objects.erase(
        m_objects.begin() + index
    );

    m_selectedIndex = -1;

    m_status = "Deleted";
}

//==================================================
// オブジェクト複製
//==================================================
void StageEditor::DuplicateSelected()
{
    if (!HasSelected())
        return;

    if (m_objects.size() >=
        static_cast<size_t>(m_maxObjects))
    {
        m_status = "Object limit reached";
        return;
    }

    StageObjectData data =
        m_objects[m_selectedIndex];

    // 元のモデルと重ならないようにする
    data.pos.x += 1.0f;

    StageObject* object =
        m_pStageManager->CreateObject(data);

    if (!object)
    {
        m_status = "Duplicate failed";
        return;
    }

    PushHistory();

    int index =
        static_cast<int>(m_objects.size());

    m_pObjects[index] = object;
    m_objects.push_back(data);

    // 複製した方を選択
    m_selectedIndex = index;

    m_status = "Duplicated";
}

//==================================================
// 全オブジェクト再構築
//==================================================
bool StageEditor::RebuildObjects(
    const std::vector<StageObjectData>& data)
{
    if (!m_pStageManager || !m_pObjects)
        return false;

    if (data.size() >
        static_cast<size_t>(m_maxObjects))
        return false;

    // 先に復元するモデルを生成
    std::vector<
        std::unique_ptr<StageObject>
    > newObjects;

    newObjects.reserve(data.size());

    for (const auto& objectData : data)
    {
        std::unique_ptr<StageObject> object(
            m_pStageManager->CreateObject(objectData)
        );

        if (!object)
            return false;

        newObjects.push_back(
            std::move(object)
        );
    }

    // 全生成成功後に古いモデルを解放
    for (int i = 0; i < m_maxObjects; ++i)
    {
        delete m_pObjects[i];
        m_pObjects[i] = nullptr;
    }

    // 新しいモデルを登録
    for (size_t i = 0; i < newObjects.size(); ++i)
    {
        m_pObjects[i] =
            newObjects[i].release();
    }

    m_objects = data;

    return true;
}

//==================================================
// 編集取り消し
//==================================================
void StageEditor::Undo()
{
    if (m_history.empty())
    {
        m_status = "Nothing to undo";
        return;
    }

    if (!RebuildObjects(m_history.back()))
    {
        m_status = "Undo failed";
        return;
    }

    m_history.pop_back();

    m_selectedIndex = -1;
    m_isMoving = false;

    m_status = "Undo complete";
}

//==================================================
// CSV保存
//==================================================
void StageEditor::Save()
{
    SaveCurrentStage();
}

bool StageEditor::SaveCurrentStage()
{
    if (!m_pStageManager || m_isMoving)
        return false;

    if (!m_pStageManager->Save(m_fileName.c_str(), m_objects))
    {
        m_status = "Save failed: " + m_pStageManager->GetError();
        OutputDebugStringA(m_status.c_str());
        OutputDebugStringA("\n");
        UpdateTitle();
        return false;
    }

    m_savedObjects = m_objects;
    m_status = "CSV saved!";
    UpdateTitle();
    return true;
}

//==================================================
// 選択中のオブジェクト描画
//==================================================
void StageEditor::Draw()
{
    if (m_mode != EditorMode::SELECT ||
        !HasSelected())
        return;

    const auto& collision =
        m_pObjects[m_selectedIndex]
        ->GetCollisionBox();

    // 黄色い当たり判定を表示
    Collision::Draw(
        collision,
        DirectX::XMFLOAT4(
            1.0f, 1.0f, 0.0f, 1.0f
        )
    );

    // オブジェクト原点
    const auto& pos =
        m_objects[m_selectedIndex].pos;

    // X軸：赤
    Geometory::AddLine(
        pos,
        { pos.x + 2.0f, pos.y, pos.z },
        { 1.0f, 0.0f, 0.0f, 1.0f }
    );

    // Y軸：緑
    Geometory::AddLine(
        pos,
        { pos.x, pos.y + 2.0f, pos.z },
        { 0.0f, 1.0f, 0.0f, 1.0f }
    );

    // Z軸：青
    Geometory::AddLine(
        pos,
        { pos.x, pos.y, pos.z + 2.0f },
        { 0.0f, 0.5f, 1.0f, 1.0f }
    );
}

//==================================================
// タイトルバー更新
//==================================================
void StageEditor::UpdateTitle()
{
    if (!GetSwapChain())
        return;

    DXGI_SWAP_CHAIN_DESC desc{};

    if (FAILED(GetSwapChain()->GetDesc(&desc)))
        return;

    char text[512];

    // 配置モード
    if (m_mode == EditorMode::PLACE)
    {
        sprintf_s(
            text,
            "HEW Stage Editor | PLACE | "
            "Type: %s | Rot: %.0f | "
            "Height: %.1f | Objects: %d/%d | %s",

            m_types[m_selectType].c_str(),
            m_rotation,
            m_heightOffset,
            static_cast<int>(m_objects.size()),
            m_maxObjects,
            m_status.c_str()
        );
    }
    // オブジェクト選択中
    else if (HasSelected())
    {
        const auto& data =
            m_objects[m_selectedIndex];

        sprintf_s(
            text,
            "HEW Stage Editor | %s | "
            "%s [%d] | Pos: %.2f, %.2f, %.2f | "
            "Rot: %.0f | Scale: %.2f, %.2f, %.2f | %s",

            m_isMoving ? "MOVE" : "SELECT",
            data.type.c_str(),
            m_selectedIndex,

            data.pos.x,
            data.pos.y,
            data.pos.z,

            data.rotate.y,

            data.scale.x,
            data.scale.y,
            data.scale.z,

            m_status.c_str()
        );
    }
    // 未選択
    else
    {
        sprintf_s(
            text,
            "HEW Stage Editor | SELECT | "
            "No selection | Objects: %d/%d | %s",

            static_cast<int>(m_objects.size()),
            m_maxObjects,
            m_status.c_str()
        );
    }

    // ファイル名と未保存マークをタイトルバーにも表示
    std::string name = m_fileName.substr(m_fileName.find_last_of("/\\") + 1);
    std::string title = std::string(text) + " | " + name + (IsDirty() ? " *" : "");
    SetWindowTextA(desc.OutputWindow, title.c_str());
}

//==================================================
// 配置する種類を選択
//==================================================
bool StageEditor::SelectType(int index)
{
    if (!m_pStageManager || !m_pObjects || m_isMoving)
        return false;

    if (index < 0 || index >= GetTypeCount())
        return false;

    // 選択モードから切り替える場合は高さ補正を戻す
    if (m_mode != EditorMode::PLACE)
        m_heightOffset = 0.0f;

    m_selectType = index;
    m_mode = EditorMode::PLACE;
    m_selectedIndex = -1;
    m_status = "Place type: " + m_types[index];
    UpdateTitle();
    return true;
}

//==================================================
// 一覧からオブジェクトを選択
//==================================================
bool StageEditor::SelectObjectByIndex(int index)
{
    if (!m_pStageManager || !m_pObjects || m_isMoving)
        return false;

    if (index < 0 || index >= static_cast<int>(m_objects.size()) ||
        !m_pObjects[index])
        return false;

    if (m_mode != EditorMode::SELECT)
        m_heightOffset = 0.0f;

    m_mode = EditorMode::SELECT;
    m_selectedIndex = index;
    m_status = "Selected " + m_objects[index].type;
    UpdateTitle();
    return true;
}

//==================================================
// 選択中のTransform変更（Inspector）
//==================================================
bool StageEditor::SetSelectedTransform(
    const DirectX::XMFLOAT3& pos,
    const DirectX::XMFLOAT3& rotate,
    const DirectX::XMFLOAT3& scale)
{
    if (!m_pStageManager || !HasSelected() ||
        m_mode != EditorMode::SELECT || m_isMoving)
        return false;

    auto finite = [](const DirectX::XMFLOAT3& v)
    {
        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    };
    auto equal = [](const DirectX::XMFLOAT3& a, const DirectX::XMFLOAT3& b)
    {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    };
    auto validScale = [](float next, float old)
    {
        // 既存CSVの値は、変更しない限り維持する
        return next == old || (next >= 0.05f && next <= 20.0f);
    };

    const auto old = m_objects[m_selectedIndex];
    if (!finite(pos) || !finite(rotate) || !finite(scale) ||
        !validScale(scale.x, old.scale.x) ||
        !validScale(scale.y, old.scale.y) ||
        !validScale(scale.z, old.scale.z))
    {
        m_status = "Invalid transform";
        UpdateTitle();
        return false;
    }

    bool rebuild = !equal(rotate, old.rotate) || !equal(scale, old.scale);
    if (!rebuild && equal(pos, old.pos))
        return true;

    PushHistory();
    auto& data = m_objects[m_selectedIndex];
    data.pos = pos;
    data.rotate = rotate;
    data.scale = scale;

    // 回転・拡縮時は既存の再生成処理を利用
    if (rebuild)
    {
        if (!RecreateObject(m_selectedIndex))
        {
            m_objects = m_history.back();
            m_history.pop_back();
            UpdateTitle();
            return false;
        }
    }
    else
    {
        // 座標変更だけならモデルを読み込み直さない
        m_pObjects[m_selectedIndex]->SetPos(pos.x, pos.y, pos.z);
    }

    m_status = "Transform changed";
    UpdateTitle();
    return true;
}


//==================================================
// 配置プレビュー更新
//==================================================
void StageEditor::UpdatePreview(
    bool hasHit,
    const DirectX::XMFLOAT3& hitPos)
{
    m_previewVisible = false;

    if (!hasHit || !m_pStageManager || !m_pObjects ||
        m_mode != EditorMode::PLACE || m_isMoving ||
        m_selectType < 0 || m_selectType >= GetTypeCount() ||
        m_objects.size() >= static_cast<size_t>(m_maxObjects))
        return;

    // 実際の配置と同じ座標・拡大率・回転を使用
    StageObjectData data{};
    data.type = m_types[m_selectType];
    data.pos = { hitPos.x, hitPos.y + m_heightOffset, hitPos.z };
    data.scale = { 1.0f, 1.0f, 1.0f };
    data.rotate = { 0.0f, m_rotation, 0.0f };

    // 種類が変わった時だけモデルを読み込む
    if (m_previewType != m_selectType)
    {
        delete m_pPreview;
        m_pPreview = nullptr;
        m_previewType = m_selectType;
        m_previewRotation = m_rotation;
        m_pPreview = m_pStageManager->CreateObject(data);
    }

    if (!m_pPreview)
        return;

    // 同じモデルを使い回して座標を更新
    m_pPreview->SetPos(data.pos.x, data.pos.y, data.pos.z);

    if (m_previewRotation != m_rotation)
    {
        m_pPreview->SetRotate(0.0f, m_rotation, 0.0f);
        m_previewRotation = m_rotation;
    }

    m_previewVisible = true;
}

//==================================================
// 配置プレビュー描画
//==================================================
void StageEditor::DrawPreview()
{
    if (m_previewVisible && m_pPreview && m_mode == EditorMode::PLACE)
        m_pPreview->DrawPreview(0.45f);
}

//==================================================
// 複数ステージ管理用の共通処理
//==================================================
namespace
{
    HWND StageDialogOwner()
    {
        DXGI_SWAP_CHAIN_DESC desc{};
        if (GetSwapChain() && SUCCEEDED(GetSwapChain()->GetDesc(&desc)))
            return desc.OutputWindow;
        return nullptr;
    }

    bool EqualVector(const DirectX::XMFLOAT3& a, const DirectX::XMFLOAT3& b)
    {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    }

    // Windows標準のファイルダイアログを使用（作業ディレクトリは変更しない）
    bool ChooseStageFile(bool open, const char* title, std::string& result)
    {
        char fileName[MAX_PATH] = {};
        char initialDir[MAX_PATH] = {};
        DWORD length = GetFullPathNameA("Assets/Stage", MAX_PATH, initialDir, nullptr);

        OPENFILENAMEA dialog{};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = StageDialogOwner();
        dialog.lpstrFilter = "Stage CSV (*.csv)\0*.csv\0\0";
        dialog.lpstrFile = fileName;
        dialog.nMaxFile = MAX_PATH;
        dialog.lpstrInitialDir = length > 0 && length < MAX_PATH ? initialDir : nullptr;
        dialog.lpstrDefExt = "csv";
        dialog.lpstrTitle = title;
        dialog.Flags = OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_EXPLORER |
            OFN_HIDEREADONLY;
        if (open)
            dialog.Flags |= OFN_FILEMUSTEXIST;

        BOOL ok = open ? GetOpenFileNameA(&dialog) : GetSaveFileNameA(&dialog);
        if (!ok)
        {
            if (CommDlgExtendedError() != 0)
                MessageBoxA(StageDialogOwner(), "File dialog failed.", "Stage Editor", MB_OK | MB_ICONERROR);
            return false;
        }

        result = fileName;
        // CSV以外の拡張子を誤って保存しないようにする
        if (result.size() < 4)
            return false;
        std::string ext = result.substr(result.size() - 4);
        for (char& c : ext)
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        if (ext != ".csv")
        {
            MessageBoxA(StageDialogOwner(), "Please select a .csv file.", "Stage Editor", MB_OK | MB_ICONWARNING);
            return false;
        }
        return true;
    }

    // 新規保存では既存ファイルを上書きしない。
    // CREATE_NEWでファイル名を確保してから既存のCSV保存処理に渡す。
    bool WriteNewStageFile(StageManager& writer, const std::string& path,
        const std::vector<StageObjectData>& data, std::string& error)
    {
        HANDLE file = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr,
            CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
        {
            error = "Cannot create file (already exists or access denied).";
            return false;
        }
        CloseHandle(file);

        if (!writer.Save(path.c_str(), data))
        {
            error = writer.GetError();
            // 自分で作成した空ファイルのみ削除
            DeleteFileA(path.c_str());
            return false;
        }
        return true;
    }

    void ShowStageError(const std::string& error)
    {
        MessageBoxA(StageDialogOwner(), error.c_str(), "Stage Editor", MB_OK | MB_ICONERROR);
    }
}

//==================================================
// 未保存の変更があるか（Undoで保存時点に戻った場合も対応）
//==================================================
bool StageEditor::IsDirty() const
{
    if (m_objects.size() != m_savedObjects.size())
        return true;

    for (size_t i = 0; i < m_objects.size(); ++i)
    {
        const auto& a = m_objects[i];
        const auto& b = m_savedObjects[i];
        if (a.type != b.type || !EqualVector(a.pos, b.pos) ||
            !EqualVector(a.rotate, b.rotate) || !EqualVector(a.scale, b.scale))
            return true;
    }
    return false;
}

//==================================================
// ステージ切り替え前の未保存確認
//==================================================
bool StageEditor::ConfirmStageChange()
{
    if (!IsDirty()) return true;

    int choice = MessageBoxA(StageDialogOwner(),
        "The current stage has unsaved changes. Save before switching?\n"
        "Yes: Save / No: Discard / Cancel: Stay on this stage",
        "Unsaved changes", MB_YESNOCANCEL | MB_ICONWARNING | MB_DEFBUTTON3);

    if (choice == IDNO) return true;
    if (choice != IDYES) return false;
    if (SaveCurrentStage()) return true;
    ShowStageError(m_status);
    return false;
}

//==================================================
// ステージ切り替え後の初期化
//==================================================
void StageEditor::FinishStageChange(const std::string& fileName)
{
    m_fileName = fileName;
    m_savedObjects = m_objects;
    m_history.clear();
    m_selectedIndex = -1;
    m_selectType = 0;
    m_mode = EditorMode::PLACE;
    m_isMoving = false;
    m_heightOffset = 0.0f;
    m_rotation = 0.0f;
    m_moveStartData = StageObjectData{};

    delete m_pPreview;
    m_pPreview = nullptr;
    m_previewType = -1;
    m_previewRotation = 0.0f;
    m_previewVisible = false;
}

//==================================================
// 新規ステージ（地形は現在のStage_1.fbxを共用）
//==================================================
bool StageEditor::NewStage()
{
    if (!m_pStageManager || !m_pObjects || m_isMoving) return false;
    std::string path;
    if (!ChooseStageFile(false, "Create new stage CSV", path)) return false;
    if (!ConfirmStageChange()) return false;

    std::vector<StageObjectData> empty;
    std::string error;
    if (!WriteNewStageFile(*m_pStageManager, path, empty, error))
    {
        m_status = "New stage failed: " + error;
        ShowStageError(m_status);
        return false;
    }

    // 空のステージには生成すべきモデルがない
    if (!RebuildObjects(empty))
    {
        m_status = "New stage initialization failed";
        ShowStageError(m_status);
        return false;
    }
    FinishStageChange(path);
    m_status = "New stage created";
    UpdateTitle();
    return true;
}

//==================================================
// CSV読み込み（成功するまで現在のステージを保持）
//==================================================
bool StageEditor::LoadStage()
{
    if (!m_pStageManager || !m_pObjects || m_isMoving) return false;
    std::string path;
    if (!ChooseStageFile(true, "Load stage CSV", path)) return false;
    if (!ConfirmStageChange()) return false;

    StageManager candidate;
    if (!candidate.Load(path.c_str()))
    {
        m_status = "Load failed: " + candidate.GetError();
        ShowStageError(m_status);
        return false;
    }
    if (candidate.GetObjects().size() > static_cast<size_t>(m_maxObjects))
    {
        m_status = "Stage object limit exceeded";
        ShowStageError(m_status);
        return false;
    }
    if (!RebuildObjects(candidate.GetObjects()))
    {
        m_status = "Stage object creation failed";
        ShowStageError(m_status);
        return false;
    }
    // StageManager内部の読み込み済み配置情報も同期
    *m_pStageManager = std::move(candidate);
    FinishStageChange(path);
    m_status = "Stage loaded";
    UpdateTitle();
    return true;
}

//==================================================
// 別名保存（新しいステージへ切り替え）
//==================================================
bool StageEditor::SaveStageAs()
{
    if (!m_pStageManager || !m_pObjects || m_isMoving) return false;
    std::string path;
    if (!ChooseStageFile(false, "Save stage as new CSV", path)) return false;
    std::string error;
    if (!WriteNewStageFile(*m_pStageManager, path, m_objects, error))
    {
        m_status = "Save As failed: " + error;
        ShowStageError(m_status);
        return false;
    }
    FinishStageChange(path);
    m_status = "Saved as new stage";
    UpdateTitle();
    return true;
}

//==================================================
// ステージ複製（現在の編集先・未保存状態は変更しない）
//==================================================
bool StageEditor::DuplicateStage()
{
    if (!m_pStageManager || !m_pObjects || m_isMoving) return false;
    std::string path;
    if (!ChooseStageFile(false, "Duplicate stage to new CSV", path)) return false;
    StageManager writer;
    std::string error;
    if (!WriteNewStageFile(writer, path, m_objects, error))
    {
        m_status = "Stage duplicate failed: " + error;
        ShowStageError(m_status);
        return false;
    }
    m_status = "Stage copy saved (current stage unchanged)";
    UpdateTitle();
    return true;
}
