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

        // 水との当たり判定
        if (CheckWaterCollision(player))
        {
            if (!m_isTouch)
            {
                // 水の噴出方向に方向転換
                if (player->ChangeDirection(m_waterAngle))
                {
                    m_isTouch = true;
                }
            }
        }
        else
        {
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

    // 水のモデル描画
    if (m_type == FIRE_HYDRANT)
    {
        DrawWater();
    }

#ifdef _DEBUG

    // トランポリンの当たり判定
    if (m_type == TRAMPOLINE)
    {
        Collision::Draw(
            m_collision,
            XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f)
        );
    }

    // 放物線状の水の当たり判定
    if (m_type == FIRE_HYDRANT)
    {
        for (int i = 0; i <= WATER_COUNT; i++)
        {
            float t = (float)i / WATER_COUNT;

            Collision::Box waterBox;

            waterBox.center = GetWaterPos(t);

            waterBox.size = XMFLOAT3(
                m_waterWidth,
                m_waterWidth,
                m_waterWidth
            );

            Collision::Draw(
                waterBox,
                XMFLOAT4(0.0f, 1.0f, 1.0f, 1.0f)
            );
        }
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
// 水のモデル描画
//==================================================
void Gimmick::DrawWater()
{
    if (m_pWaterModel == nullptr)
    {
        return;
    }

    for (int i = 0; i < WATER_COUNT; i++)
    {
        // 水を放物線に沿って移動させる
        float t = fmodf(
            (float)i / WATER_COUNT
            + m_waterTime * 0.15f,
            1.0f
        );

        // 水の座標
        XMFLOAT3 waterPos = GetWaterPos(t);

        // 水の進行方向を計算
        float nextT = fminf(t + 0.001f, 1.0f);
        float prevT = fmaxf(t - 0.001f, 0.0f);

        XMFLOAT3 nextPos = GetWaterPos(nextT);
        XMFLOAT3 prevPos = GetWaterPos(prevT);

        float dx = nextPos.x - prevPos.x;
        float dy = nextPos.y - prevPos.y;
        float dz = nextPos.z - prevPos.z;

        float horizontal = sqrtf(dx * dx + dz * dz);

        // 水の進行方向にモデルを傾ける
        float pitch = XMConvertToDegrees(
            atan2f(horizontal, dy)
        );

        float yaw = XMConvertToDegrees(
            atan2f(dx, dz)
        );

        // 水の表示サイズ
        XMFLOAT3 waterScale(
            m_waterWidth * 0.3f,
            m_waterWidth * 0.6f,
            m_waterWidth * 0.3f
        );

        // 水の回転
        XMFLOAT3 waterRotate(
            pitch,
            yaw,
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
}

bool Gimmick::CheckWaterCollision(Player* player)
{
    if (player == nullptr)
    {
        return false;
    }

    Collision::Box playerBox =
        player->GetCollisionBox();

    bool isHit = false;

    for (int i = 0; i <= WATER_COUNT; i++)
    {
        float t = (float)i / WATER_COUNT;

        Collision::Box waterBox;

        // 放物線上の座標
        waterBox.center = GetWaterPos(t);

        // 水の当たり判定サイズ
        waterBox.size = XMFLOAT3(
            m_waterWidth,
            m_waterWidth,
            m_waterWidth
        );

        Collision::Result result =
            Collision::Hit(playerBox, waterBox);

        if (result.isHit)
        {
            isHit = true;
            break;
        }
    }

    return isHit;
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

}

//==================================================
// 当たり判定サイズ設定
//==================================================
void Gimmick::SetScale(float x, float y, float z)
{
    m_scale = XMFLOAT3(x, y, z);

    m_collision.size = m_scale;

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

}

XMFLOAT3 Gimmick::GetWaterPos(float t) const
{
    // 消火栓の上面
    float top = m_pos.y + m_scale.y * 0.5f;

    // 水の噴出方向
    float rad = XMConvertToRadians(m_waterAngle);

    // 水平方向の移動距離
    float distance = m_waterDistance * t;

    // 放物線の高さ
    float height =
        4.0f * m_waterHeight * t * (1.0f - t);

    // 最終的に地面に落ちるようにする
    float y = top * (1.0f - t) + height;

    return XMFLOAT3(
        m_pos.x + sinf(rad) * distance,
        y,
        m_pos.z + cosf(rad) * distance
    );
}