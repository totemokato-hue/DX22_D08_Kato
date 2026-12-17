#pragma once
#include "Shader.h"
#include "MeshBuffer.h"
#include "Model.h"



//破片構造体
struct Debris
{
	DirectX::XMFLOAT3 pos;    // 位置
	DirectX::XMFLOAT3 move;   // 移動量
	DirectX::XMFLOAT3 rotate; // 回転
	DirectX::XMFLOAT3 rotSpeed; // 回転速度
	float life;               // 寿命
	float size;				  // サイズ
};

class CDebris {
public:
	CDebris();
	~CDebris();

	void DebrisCreate(DirectX::XMFLOAT3 m_hitpos);
	bool UpdateDebris();//破片更新処理
	void DrawDebris();  //破片描画処理
private:
	std::vector<Debris> m_debris;   //破片ベクター
		
};

