#include "Collision.h"

Collision::Result Collision::Hit(Box a, Box b)
{
	//結果を格納する変数を準備
	Result out = {};

	//計算用の型に変換
	DirectX::XMVECTOR vPosA = DirectX::XMLoadFloat3(&a.center);
	DirectX::XMVECTOR vPosB = DirectX::XMLoadFloat3(&b.center);
	DirectX::XMVECTOR vSizeA = DirectX::XMLoadFloat3(&a.size);
	DirectX::XMVECTOR vSizeB = DirectX::XMLoadFloat3(&b.size);

	//ボックスの半分のサイズを取得
	vSizeA = DirectX::XMVectorScale(vSizeA, 0.5f);
	vSizeB = DirectX::XMVectorScale(vSizeB, 0.5f);

	//ボックスの各軸の最大値、最小値を取得
	DirectX::XMVECTOR vMaxA = DirectX::XMVectorAdd(vPosA, vSizeA);
	DirectX::XMVECTOR vMinA = DirectX::XMVectorSubtract(vPosA, vSizeA);
	DirectX::XMVECTOR vMaxB = DirectX::XMVectorAdd(vPosB, vSizeB);
	DirectX::XMVECTOR vMinB = DirectX::XMVectorSubtract(vPosB, vSizeB);
	DirectX::XMFLOAT3 maxA, minA, maxB, minB;
	DirectX::XMStoreFloat3(&maxA, vMaxA);
	DirectX::XMStoreFloat3(&minA, vMinA);
	DirectX::XMStoreFloat3(&maxB, vMaxB);
	DirectX::XMStoreFloat3(&minB, vMinB);

	//判定前はヒットしていないとみなす
	out.isHit = false;

	//ボックスの各軸同士の関係から当たり判定を行う
	if (maxA.x >= minB.x && minA.x <= maxB.x) {
		if (maxA.y >= minB.y && minA.y <= maxB.y) {
			if (maxA.z >= minB.z && minA.z <= maxB.z) {
				//ヒット
				out.isHit = true;
			}
		}
	}

	return out;
}

Collision::Result Collision::Hit(Sphere a, Sphere b)
{
	//結果を格納する変数を準備
	Result out = {};

	//計算用の型に変換
	DirectX::XMVECTOR vPosA = DirectX::XMLoadFloat3(&a.center);
	DirectX::XMVECTOR vPosB = DirectX::XMLoadFloat3(&b.center);

	//２点の位置から距離からベクトルを計算
	DirectX::XMVECTOR vDist = DirectX::XMVectorSubtract(vPosA, vPosB);

	//距離ベクトルからの長さを取得
	DirectX::XMVECTOR vLen = DirectX::XMVector3Length(vDist);
	float length;
	DirectX::XMStoreFloat(&length, vLen);
	//球の半径と２点間の距離から球の当たり判定を計算
	out.isHit = length <= a.radius + b.radius;

	return out;
}

// 当たり判定の表示
void Collision::Draw(Box box)
{
    using namespace DirectX;

    // 当たり判定の中心座標
    const XMFLOAT3& c = box.center;

    // 当たり判定の半サイズ
    const float x = box.size.x * 0.5f;
    const float y = box.size.y * 0.5f;
    const float z = box.size.z * 0.5f;

    // ボックスの8頂点
    XMFLOAT3 vertices[8] =
    {
        { c.x - x, c.y - y, c.z - z }, // 0
        { c.x + x, c.y - y, c.z - z }, // 1
        { c.x + x, c.y + y, c.z - z }, // 2
        { c.x - x, c.y + y, c.z - z }, // 3

        { c.x - x, c.y - y, c.z + z }, // 4
        { c.x + x, c.y - y, c.z + z }, // 5
        { c.x + x, c.y + y, c.z + z }, // 6
        { c.x - x, c.y + y, c.z + z }, // 7
    };

    // 描画色（緑色）
    const XMFLOAT4 color = {
        0.0f, 1.0f, 0.0f, 1.0f
    };

    // 12本の辺
    const int edges[12][2] =
    {
        // 手前
        { 0, 1 },
        { 1, 2 },
        { 2, 3 },
        { 3, 0 },

        // 奥
        { 4, 5 },
        { 5, 6 },
        { 6, 7 },
        { 7, 4 },

        // 手前と奥を接続
        { 0, 4 },
        { 1, 5 },
        { 2, 6 },
        { 3, 7 },
    };

    // ラインを登録
    for (int i = 0; i < 12; ++i)
    {
        Geometory::AddLine(
            vertices[edges[i][0]],
            vertices[edges[i][1]],
            color
        );
    }
}

