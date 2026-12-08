#include "Gimmick.h"
#include "player.h"
#include "Geometory.h"
#include "ShaderList.h"
#include "Input.h"
#include <cmath>

using namespace DirectX;

//==================================================
// コンストラクタ
//==================================================

Gimmick::Gimmick(Type type)
    : m_type(type)
    , m_pModel(nullptr)
    , m_pWaterModel(nullptr)
    , m_pos(0.0f, 0.0f, 0.0f)
    , m_scale(1.0f, 1.0f, 1.0f)
    , m_modelScale(1.0f, 1.0f, 1.0f)
    , m_rotate(0.0f, 0.0f, 0.0f)
    , m_collision{
        XMFLOAT3(0.0f, 0.0f, 0.0f),
        XMFLOAT3(1.0f, 1.0f, 1.0f)
    }
    , m_waterCollision{}
    , m_angle(90.0f)
    , m_isTouch(false)
    , m_waterHeight(5.0f)
    , m_waterWidth(1.0f)
    , m_waterTime(0.0f)
{
    switch (m_type)
    {
    case TRAMPOLINE:

        // トランポリンのモデル
        m_pModel = LoadModel(
            "Assets/Model/Gimmick/Trampoline.fbx"
        );

        SetScale(2.0f, 0.5f, 2.0f);
        SetModelScale(1.0f, 1.0f, 1.0f);

        break;

    case FIRE_HYDRANT:

        // 消火栓のモデル
        m_pModel = LoadModel(
            "Assets/Model/Gimmick/FireHydrant.fbx"
        );

        // 水のモデル
        m_pWaterModel = LoadModel(
            "Assets/Model/Gimmick/Water.fbx"
        );

        SetScale(1.0f, 2.0f, 1.0f);
        SetModelScale(1.0f, 1.0f, 1.0f);

        break;
    }

    UpdateWaterCollision();
}

//==================================================
// デストラクタ
//==================================================

Gimmick::~Gimmick()
{
    delete m_pModel;
    m_pModel = nullptr;

    delete m_pWaterModel;
    m_pWaterModel = nullptr;
}

//==================================================
// モデル読み込み
//==================================================

Model* Gimmick::LoadModel(const char* file)
{
    Model* model = new Model();

    if (!model->Load(file, 1.0f, Model::None))
    {
        MessageBox(
            NULL,
            file,
            "Gimmick model load failed",
            MB_OK
        );

        delete model;
        return nullptr;
    }

    return model;
}

//==================================================
// 更新処理
//==================================================

void Gimmick::Update(
    Player* player,
    const XMFLOAT3& oldPos)
{
    if (player == nullptr)
    {
        return;
    }

    // ESCキーでリセット
    if (IsKeyTrigger(VK_ESCAPE))
    {
        Reset();
        return;
    }

    switch (m_type)
    {
    case TRAMPOLINE:
    {
        // トランポリンの跳ね返り処理
        player->Bounce(m_collision, oldPos);

        break;
    }

    case FIRE_HYDRANT:
    {
        // 水のアニメーション
        m_waterTime += 0.1f;

        // 水の当たり判定を更新
        UpdateWaterCollision();

        Collision::Box playerBox =
            player->GetCollisionBox();

        Collision::Result result =
            Collision::Hit(
                playerBox,
                m_waterCollision
            );

        if (result.isHit)
        {
            // 水に触れた瞬間だけ方向転換
            if (!m_isTouch)
            {
                if (player->ChangeDirection(m_angle))
                {
                    m_isTouch = true;
                }
            }
        }
        else
        {
            // 水から離れたら再使用可能
            m_isTouch = false;
        }

        break;
    }
    }
}

//==================================================
// 描画処理
//==================================================

void Gimmick::Draw()
{
    // ギミック本体のモデル描画
    DrawModel(
        m_pModel,
        m_pos,
        m_modelScale,
        m_rotate
    );

    // 消火栓の場合は水も描画
    if (m_type == FIRE_HYDRANT)
    {
        DrawWater();
    }

#ifdef _DEBUG

    // 本体の当たり判定
    Collision::Draw(
        m_collision,
        XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f)
    );

    // 水の当たり判定
    if (m_type == FIRE_HYDRANT)
    {
        Collision::Draw(
            m_waterCollision,
            XMFLOAT4(0.0f, 1.0f, 1.0f, 1.0f)
        );
    }

    Geometory::DrawLines();

#endif
}

//==================================================
// 共通モデル描画
//==================================================

void Gimmick::DrawModel(
    Model* model,
    const XMFLOAT3& pos,
    const XMFLOAT3& scale,
    const XMFLOAT3& rotate)
{
    if (model == nullptr)
    {
        return;
    }

    // 拡大行列
    XMMATRIX S = XMMatrixScaling(
        scale.x,
        scale.y,
        scale.z
    );

    // 回転行列
    XMMATRIX Rx = XMMatrixRotationX(
        XMConvertToRadians(rotate.x)
    );

    XMMATRIX Ry = XMMatrixRotationY(
        XMConvertToRadians(rotate.y)
    );

    XMMATRIX Rz = XMMatrixRotationZ(
        XMConvertToRadians(rotate.z)
    );

    XMMATRIX R = Rx * Ry * Rz;

    // 移動行列
    XMMATRIX T = XMMatrixTranslation(
        pos.x,
        pos.y,
        pos.z
    );

    // ワールド行列
    XMMATRIX world = S * R * T;

    XMFLOAT4X4 fworld;

    XMStoreFloat4x4(
        &fworld,
        XMMatrixTranspose(world)
    );

    ShaderList::SetWorld(fworld);

    // 頂点シェーダー
    model->SetVertexShader(
        ShaderList::GetVS(ShaderList::VS_WORLD)
    );

    // ピクセルシェーダー
    model->SetPixelShader(
        ShaderList::GetPS(ShaderList::PS_LAMBERT)
    );

    // メッシュごとに描画
    for (unsigned int i = 0;
        i < model->GetMeshNum(); i++)
    {
        const Model::Mesh* mesh =
            model->GetMesh(i);

        if (mesh == nullptr)
        {
            continue;
        }

        const Model::Material* material =
            model->GetMaterial(mesh->materialID);

        if (material == nullptr)
        {
            continue;
        }

        ShaderList::SetMaterial(*material);

        model->Draw(i);
    }
}

//==================================================
// 水の当たり判定
//==================================================

void Gimmick::UpdateWaterCollision()
{
    // 消火栓の上面
    float top =
        m_pos.y + m_scale.y * 0.5f;

    // 水の中心座標
    m_waterCollision.center = XMFLOAT3(
        m_pos.x,
        top + m_waterHeight * 0.5f,
        m_pos.z
    );

    // 水の当たり判定サイズ
    m_waterCollision.size = XMFLOAT3(
        m_waterWidth,
        m_waterHeight,
        m_waterWidth
    );
}

//==================================================
// 水のモデル描画
//==================================================

void Gimmick::DrawWater()
{
    if (m_pWaterModel == nullptr)
    {
        return;
    }

    // 水の中心座標
    XMFLOAT3 waterPos =
        m_waterCollision.center;

    // 水の太さを少し変化させる
    float wave =
        1.0f + sinf(m_waterTime) * 0.1f;

    // 水の表示サイズ
    XMFLOAT3 waterScale(
        m_waterWidth * wave,
        m_waterHeight,
        m_waterWidth * wave
    );

    // 水を回転させる
    XMFLOAT3 waterRotate(
        0.0f,
        m_waterTime * 20.0f,
        0.0f
    );

    // 水のモデルを描画
    DrawModel(
        m_pWaterModel,
        waterPos,
        waterScale,
        waterRotate
    );
}

//==================================================
// リセット
//==================================================

void Gimmick::Reset()
{
    m_isTouch = false;
    m_waterTime = 0.0f;
}

//==================================================
// 座標設定
//==================================================

void Gimmick::SetPos(float x, float y, float z)
{
    m_pos = XMFLOAT3(x, y, z);

    m_collision.center = m_pos;

    UpdateWaterCollision();
}

//==================================================
// 当たり判定サイズ設定
//==================================================

void Gimmick::SetScale(float x, float y, float z)
{
    m_scale = XMFLOAT3(x, y, z);

    m_collision.size = m_scale;

    UpdateWaterCollision();
}

//==================================================
// モデルサイズ設定
//==================================================

void Gimmick::SetModelScale(
    float x, float y, float z)
{
    m_modelScale = XMFLOAT3(x, y, z);
}

//==================================================
// モデル回転設定
//==================================================

void Gimmick::SetRotate(float x, float y, float z)
{
    m_rotate = XMFLOAT3(x, y, z);
}

//==================================================
// 水のサイズ設定
//==================================================

void Gimmick::SetWaterSize(float width, float height)
{
    m_waterWidth = fmaxf(width, 0.01f);
    m_waterHeight = fmaxf(height, 0.01f);

    UpdateWaterCollision();
}