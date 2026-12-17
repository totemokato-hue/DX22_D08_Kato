#include "Enemy.h"
#include "ShaderList.h"
#include "Geometory.h"
#include "HitStop.h"
#include <cmath>

using namespace DirectX;

Enemy::Enemy()
    : m_pos(0.0f, 0.0f, 0.0f)
    , m_scale(1.0f, 1.0f, 1.0f)
    , m_collision{
        XMFLOAT3(0.0f, 0.0f, 0.0f),
        XMFLOAT3(1.0f, 1.0f, 1.0f)
    }
    , m_isAlive(true)
    , m_pModel(nullptr)
    , m_pHitStop(nullptr)
{

    m_pModel = new Model();

    if (!m_pModel->Load("Assets/Model/Enemy/Enemy_4.0.fbx", 1.0f, Model::ZFlip))
    {
        MessageBox(NULL, "error", "Enemy model failed", MB_OK);
    }

    // テクスチャを直接読み込む
    m_pEnemyTexture = new Texture();

    if (FAILED(m_pEnemyTexture->Create("Assets/Model/Enemy/Enemy_texture_3.png")))
    {
        MessageBoxA(
            NULL,
            "Enemy Texture Load Error",
            "Error",
            MB_OK
        );

        delete m_pEnemyTexture;
        m_pEnemyTexture = nullptr;
    }
}

Enemy::~Enemy()
{
    if (m_pModel)
    {
        delete m_pModel;
        m_pModel = nullptr;
    }

    delete m_pEnemyTexture;
    m_pEnemyTexture = nullptr;

}

void Enemy::Update()
{
    // 吹き飛んでいない場合は処理しない
    if (!m_isFlying)
    {
        return;
    }

    // ヒットストップ中は停止
    if (m_pHitStop &&
        m_pHitStop->IsHitStopActive())
    {
        return;
    }

    // 重力
    m_velocity.y -= 0.025f;

    // 座標更新
    m_pos.x += m_velocity.x;
    m_pos.y += m_velocity.y;
    m_pos.z += m_velocity.z;

    // 吹き飛びながら回転
    m_rotate.x += 15.0f;
    m_rotate.y += 5.0f;
    m_rotate.z += 10.0f;

    // 着地判定
    if (m_pos.y <= m_startPos.y &&
        m_velocity.y < 0.0f)
    {
        m_pos.y = m_startPos.y;

        // 移動停止
        m_velocity = { 0.0f, 0.0f, 0.0f };

        // 倒れた状態にする
        m_rotate.x = 90.0f;
        m_rotate.z = 0.0f;

        m_isFlying = false;
    }

    // 当たり判定の座標更新
    m_collision.center = m_pos;
}

void Enemy::Draw()
{
    // モデルがない場合のみ描画しない
    if (m_pModel == nullptr)
    {
        return;
    }

    // 拡大行列
    XMMATRIX S = XMMatrixScaling(
        m_scale.x,
        m_scale.y,
        m_scale.z
    );

    // 回転行列
    XMMATRIX Rx = XMMatrixRotationX(
        XMConvertToRadians(m_rotate.x)
    );

    XMMATRIX Ry = XMMatrixRotationY(
        XMConvertToRadians(m_rotate.y)
    );

    XMMATRIX Rz = XMMatrixRotationZ(
        XMConvertToRadians(m_rotate.z)
    );

    XMMATRIX R = Rx * Ry * Rz;

    // 移動行列
    XMMATRIX T = XMMatrixTranslation(
        m_pos.x,
        m_pos.y,
        m_pos.z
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
    m_pModel->SetVertexShader(
        ShaderList::GetVS(ShaderList::VS_WORLD)
    );

    // ピクセルシェーダー
    m_pModel->SetPixelShader(
        ShaderList::GetPS(ShaderList::PS_LAMBERT)
    );

    // モデル描画
    for (unsigned int i = 0;
        i < m_pModel->GetMeshNum(); i++)
    {
        const Model::Mesh* mesh =
            m_pModel->GetMesh(i);

        if (mesh == nullptr)
            continue;

        const Model::Material* src =
            m_pModel->GetMaterial(mesh->materialID);

        if (src == nullptr)
            continue;

        Model::Material material = *src;

        // テクスチャを上書き
        if (m_pEnemyTexture != nullptr)
        {
            material.pTexture = m_pEnemyTexture;
        }

        // モデルが暗くなるのを防ぐ
        material.diffuse =
            XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);

        material.ambient =
            XMFLOAT4(0.7f, 0.7f, 0.7f, 1.0f);

        ShaderList::SetMaterial(material);

        m_pModel->Draw(i);
    }

#ifdef _DEBUG

    // 倒される前だけ当たり判定を表示
    if (m_isAlive)
    {
        Collision::Draw(
            m_collision,
            XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f)
        );
    }

#endif
}

void Enemy::SetPos(float x, float y, float z)
{
    m_pos = XMFLOAT3(x, y, z);

    // 初期座標を保存
    m_startPos = m_pos;

    m_collision.center = m_pos;
}

void Enemy::SetScale(float x, float y, float z)
{
    m_scale = XMFLOAT3(x, y, z);
    m_collision.size.x = 10.0f * m_scale.x;
    m_collision.size.y = 30.0f * m_scale.y;
    m_collision.size.z = 10.0f * m_scale.z;

    m_collision.center.y += m_collision.size.y / 2;
}

void Enemy::Hit(const XMFLOAT3& velocity)
{
    // すでに倒されている場合
    if (!m_isAlive)
    {
        return;
    }

    // 水平方向の移動量
    float length = sqrtf(
        velocity.x * velocity.x +
        velocity.z * velocity.z
    );

    // 吹き飛ぶ強さ
    float power = 0.35f;

    if (length > 0.000001f)
    {
        m_velocity.x =
            velocity.x / length * power;

        m_velocity.z =
            velocity.z / length * power;
    }
    else
    {
        m_velocity.x = 0.0f;
        m_velocity.z = power;
    }

    // 上方向に吹き飛ばす
    m_velocity.y = 0.45f;

    // 吹き飛び開始
    m_isFlying = true;

    // 再衝突を防止
    m_isAlive = false;
}

void Enemy::Reset()
{
    // 初期位置に戻す
    m_pos = m_startPos;

    // 移動量と回転をリセット
    m_velocity = { 0.0f, 0.0f, 0.0f };
    m_rotate = { 0.0f, 0.0f, 0.0f };

    // 状態をリセット
    m_isAlive = true;
    m_isFlying = false;

    m_collision.center = m_pos;
    m_collision.center.y += m_collision.size.y / 2;
}

void Enemy::SetHitStop(HitStop* pHitStop)
{
    m_pHitStop = pHitStop;
}

bool Enemy::GetHit()
{
    return m_isAlive;
}
