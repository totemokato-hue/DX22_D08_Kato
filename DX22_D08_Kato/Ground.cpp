// Ground.cpp

//＝＝＝インクルード＝＝＝
#include "Ground.h"

#include <DirectXCollision.h>
#include <limits>

#include "Geometory.h"
#include "ShaderList.h"

//==== コンストラクタ ====
Ground::Ground()
	:m_pModel(nullptr)
	, m_pos(0.0f, 0.0f, 0.0f)
	, m_scale(1.0f, 1.0f, 1.0f)
	, m_rotate(0.0f,0.0f,0.0f)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/Map/Stage_1.fbx", 1.0f)) {  //倍率と反転は省略可
		MessageBox(NULL, "モデルの読み込み失敗", "エラー", MB_OK);
	}

}

//==== デストラクタ ====
Ground::~Ground()
{
	if (m_pModel) {
		delete m_pModel;
		m_pModel = nullptr;
	}

}

//==== 更新処理 ====
void Ground::Update()
{

}

//==== 描画処理 ====
void Ground::Draw()
{
	if (m_pModel) {

		//モデルを表示するためのワールド行列を計算
		DirectX::XMFLOAT4X4 fworld;
		DirectX::XMMATRIX world;

		DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
		DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
		DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(m_rotate.x));
		DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(m_rotate.y));
		DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(m_rotate.z));
		DirectX::XMMATRIX R = Rx * Ry * Rz; //回転行列のみをかけ合わせて格納
		world = S * R * T;
		world = DirectX::XMMatrixTranspose(world);
		DirectX::XMStoreFloat4x4(&fworld, world);

		//シェーダーに必要なデータを設定
		ShaderList::SetWorld(fworld);
		

		//モデルに使用する各種シェーダーを設定
		m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
		m_pModel->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

		//メッシュ別にモデルを表示
		for (int i = 0; i < m_pModel->GetMeshNum(); ++i) {

			//モデルのメッシュを取得
			const Model::Mesh* mesh = m_pModel->GetMesh(i);

			//メッシュに割り当てられているマテリアルを取得
			Model::Material material = *m_pModel->GetMaterial(mesh->materialID);

			//環境光
			material.ambient.x = 0.7f;  //赤
			material.ambient.y = 0.7f;  //緑
			material.ambient.z = 0.7f;  //青

			//material.specular.x = 0.0f;
			//material.specular.y = 0.0f;
			//material.specular.z = 0.0f;

			//シェーダーへマテリアルを設定
			ShaderList::SetMaterial(material);

			//モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更)
			m_pModel->Draw(i);
		}
	}

}

//==== 座標の設定 ====
void Ground::SetPos(float x, float y, float z)
{
	m_pos.x = x;
	m_pos.y = y;
	m_pos.z = z;
}

//==== 拡大率の設定 ====
void Ground::SetScale(float x, float y, float z)
{
	m_scale.x = x;
	m_scale.y = y;
	m_scale.z = z;
}

void Ground::SetRotate(float x, float y, float z)
{
	m_rotate = { x,y,z };
}

//==== 座標の受け渡し ====	
DirectX::XMFLOAT3 Ground::GetPos()
{
	return m_pos;
}

//==== レイと地面の交差判定 ====
bool Ground::Raycast(
    const DirectX::XMFLOAT3& origin,
    const DirectX::XMFLOAT3& direction,
    DirectX::XMFLOAT3& hitPos)
{
    using namespace DirectX;

    if (!m_pModel)
        return false;

    // 描画時と同じワールド行列を生成
    XMMATRIX T = XMMatrixTranslation(
        m_pos.x, m_pos.y, m_pos.z);

    XMMATRIX S = XMMatrixScaling(
        m_scale.x, m_scale.y, m_scale.z);

    XMMATRIX Rx = XMMatrixRotationX(
        XMConvertToRadians(m_rotate.x));

    XMMATRIX Ry = XMMatrixRotationY(
        XMConvertToRadians(m_rotate.y));

    XMMATRIX Rz = XMMatrixRotationZ(
        XMConvertToRadians(m_rotate.z));

    XMMATRIX world = S * Rx * Ry * Rz * T;

    // レイ情報
    XMVECTOR rayOrigin = XMLoadFloat3(&origin);

    XMVECTOR rayDirection = XMLoadFloat3(&direction);

    if (XMVectorGetX(
        XMVector3LengthSq(rayDirection)) <= 0.0f)
    {
        return false;
    }

    rayDirection = XMVector3Normalize(rayDirection);

    // 最も近い交点を保存
    float nearestDistance =
        (std::numeric_limits<float>::max)();

    bool isHit = false;

    // 全メッシュを確認
    for (unsigned int i = 0;
        i < m_pModel->GetMeshNum(); ++i)
    {
        const Model::Mesh* mesh =
            m_pModel->GetMesh(i);

        if (!mesh)
            continue;

        // 三角形ごとに判定
        for (size_t j = 0;
            j + 2 < mesh->indices.size(); j += 3)
        {
            unsigned long index0 = mesh->indices[j];
            unsigned long index1 = mesh->indices[j + 1];
            unsigned long index2 = mesh->indices[j + 2];

            // インデックス範囲確認
            if (index0 >= mesh->vertices.size() ||
                index1 >= mesh->vertices.size() ||
                index2 >= mesh->vertices.size())
            {
                continue;
            }

            // 頂点をワールド座標へ変換
            XMVECTOR v0 = XMVector3TransformCoord(
                XMLoadFloat3(&mesh->vertices[index0].pos),
                world
            );

            XMVECTOR v1 = XMVector3TransformCoord(
                XMLoadFloat3(&mesh->vertices[index1].pos),
                world
            );

            XMVECTOR v2 = XMVector3TransformCoord(
                XMLoadFloat3(&mesh->vertices[index2].pos),
                world
            );

            float distance = 0.0f;

            // レイと三角形の交差判定
            if (TriangleTests::Intersects(
                rayOrigin,
                rayDirection,
                v0, v1, v2,
                distance))
            {
                if (distance >= 0.0f &&
                    distance < nearestDistance)
                {
                    nearestDistance = distance;
                    isHit = true;
                }
            }
        }
    }

    // 交点が存在しない
    if (!isHit)
        return false;

    // 交点のワールド座標を計算
    XMVECTOR result = XMVectorAdd(
        rayOrigin,
        XMVectorScale(
            rayDirection,
            nearestDistance
        )
    );

    XMStoreFloat3(&hitPos, result);

    return true;
}