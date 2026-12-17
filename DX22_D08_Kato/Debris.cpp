#include "Debris.h"
#include <random>
#include "Defines.h"
#include "Geometory.h"


CDebris::CDebris()
	: m_debris{}
{
}

CDebris::~CDebris()
{
}

void CDebris::DebrisCreate(DirectX::XMFLOAT3 m_hitpos)
{
    // 破片を生成
    m_debris.clear();

    static std::mt19937 random(std::random_device{}());

    std::uniform_real_distribution<float> angle(0.0f, 360.0f);
    std::uniform_real_distribution<float> speed(0.5f, 1.5f);
    std::uniform_real_distribution<float> height(1.0f, 2.5f);
    std::uniform_real_distribution<float> size(0.1f, 0.25f);
    std::uniform_real_distribution<float> rotation(-10.0f, 10.0f);

    for (int i = 0; i < 20; i++)
    {
        Debris debris{};

        float rad = DirectX::XMConvertToRadians(angle(random));
        float spd = speed(random);
        
        debris.pos = m_hitpos;

        debris.pos.y += 0.05f;

        debris.move = {
            sinf(rad) * spd,
            height(random),
            cosf(rad) * spd
        };

        debris.rotate = {
            angle(random),
            angle(random),
            angle(random)
        };

        debris.rotSpeed = {
            rotation(random),
            rotation(random),
            rotation(random)
        };

        debris.life = 1.5f;
        debris.size = size(random);

        m_debris.push_back(debris);
    }

}

bool CDebris::UpdateDebris()
{
    for (auto itr = m_debris.begin(); itr != m_debris.end();)
    {
        // 重力
        itr->move.y -= GRAVITY * 0.1f;

        // 移動
        itr->pos.x += itr->move.x * 0.1f;
        itr->pos.y += itr->move.y * 0.1f;
        itr->pos.z += itr->move.z * 0.1f;

        // 回転
        itr->rotate.x += itr->rotSpeed.x;
        itr->rotate.y += itr->rotSpeed.y;
        itr->rotate.z += itr->rotSpeed.z;

        // 寿命
        itr->life -= 1.0f / 60.0f;

        // 寿命が尽きたら削除
        if (itr->life <= 0.0f || itr->pos.y < 0.0f)
        {
            itr = m_debris.erase(itr);
        }
        else
        {
            ++itr;
        }
    }

    return m_debris.empty();
}

void CDebris::DrawDebris()
{
    for (auto& debris : m_debris)
    {
        // 拡大
        DirectX::XMMATRIX S =
            DirectX::XMMatrixScaling(
                debris.size,
                debris.size,
                debris.size
            );

        // 回転
        DirectX::XMMATRIX Rx =
            DirectX::XMMatrixRotationX(
                DirectX::XMConvertToRadians(debris.rotate.x));

        DirectX::XMMATRIX Ry =
            DirectX::XMMatrixRotationY(
                DirectX::XMConvertToRadians(debris.rotate.y));

        DirectX::XMMATRIX Rz =
            DirectX::XMMatrixRotationZ(
                DirectX::XMConvertToRadians(debris.rotate.z));

        DirectX::XMMATRIX R = Rx * Ry * Rz;

        // 移動
        DirectX::XMMATRIX T =
            DirectX::XMMatrixTranslation(
                debris.pos.x,
                debris.pos.y,
                debris.pos.z
            );

        // ワールド行列
        DirectX::XMMATRIX mat = S * R * T;
        mat = DirectX::XMMatrixTranspose(mat);

        DirectX::XMFLOAT4X4 fMat;
        DirectX::XMStoreFloat4x4(&fMat, mat);

        Geometory::SetWorld(fMat);
        Geometory::DrawBox();
    }
}
