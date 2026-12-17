#include "Geometory.h"

void Geometory::MakeBox()
{
	//--- 頂点の作成
	Vertex vtx[] = {
		//正面
		{{-0.5f,0.5f,-0.5f},{0.0f,0.0f}}, //0
		{{0.5f,0.5f,-0.5f},{1.0f,0.0f}},  //1
		{{-0.5f,-0.5f,-0.5f},{0.0f,1.0f}},//2
		{{0.5f,-0.5f,-0.5f},{1.0f,1.0f}}, //3
		//右面
		{{0.5f,0.5f,-0.5f},{0.0f,0.0f}},  //4
		{{0.5f,0.5f, 0.5f},{1.0f,0.0f}},  //5
		{{0.5f,-0.5f,-0.5f},{0.0f,1.0f}},  //6
		{{0.5f,-0.5f, 0.5f},{1.0f,1.0f}},  //7
		//後面
		{{0.5f,0.5f, 0.5f},{0.0f,0.0f}},  //8
		{{-0.5f,0.5f, 0.5f},{1.0f,0.0f}},  //9
		{{0.5f,-0.5f, 0.5f},{0.0f,1.0f}},  //10
		{{-0.5f,-0.5f, 0.5f},{1.0f,1.0f}},  //11
		//左面
		{{-0.5f,0.5f, 0.5f},{0.0f,0.0f}},  //12
		{{-0.5f,0.5f, -0.5f},{1.0f,0.0f}},  //13
		{{-0.5f,-0.5f, 0.5f},{0.0f,1.0f}},  //14
		{{-0.5f,-0.5f, -0.5f},{1.0f,1.0f}},  //15
		//上面
		{{0.5f,0.5f, 0.5f},{0.0f,0.0f}},  //16
		{{-0.5f,0.5f, 0.5f},{1.0f,0.0f}},  //17
		{{0.5f,0.5f, -0.5f},{0.0f,1.0f}},  //18
		{{-0.5f,0.5f, -0.5f},{1.0f,1.0f}},  //19
		//下面
		{{-0.5f,-0.5f, -0.5f},{1.0f,1.0f}},  //20
		{{0.5f,-0.5f, -0.5f},{1.0f,0.0f}},  //21
		{{-0.5f,-0.5f, 0.5f},{0.0f,1.0f}},  //22
		{{0.5f,-0.5f, 0.5f},{0.0f,0.0f}},  //23
	
	};
	//--- インデックスの作成
	int idx[] = {
		0,1,2,1,3,2,//前面
		4,5,6,5,7,6,//右面
		8,9,10,9,11,10,//裏面
		12,13,14,13,15,14,//左面
		18,17,16,18,19,17,//上面
		20,21,22,21,23,22//下面
	};
	// バッファの作成
	MeshBuffer::Description desc = {};
	desc.pVtx = vtx;//頂点のデータ
	desc.vtxCount = 24;
	desc.vtxSize = 20;
	desc.pIdx = idx;
	desc.idxCount = 36;
	desc.idxSize = 4;
	desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	m_pBox = new MeshBuffer;
	m_pBox->Create(desc);
}

void Geometory::MakeCylinder()
{
	int polygon;
	float x;
	float y;
	float z;
	polygon = 5;
	// 頂点を格納する配列
	std::vector<Vertex> vtx(polygon * 2);



	for (int i = 0; i < polygon; i++)
	{
		float angle = DirectX::XM_2PI * i / polygon;
		x = cosf(angle);
		y = 1.0f;
		z = sinf(angle);

		//--- 頂点の作成
		// 天面、底面
		vtx[i] =
		{ {x,y,z},{0,0} };


		// 底面の頂点
		vtx[polygon + i] = { {x, -y, z}, {0, 0} };
	}




	//--- インデックスの作成
	std::vector<int> idx;
	{
		// ====================================
		// 天面
		// ====================================
		for (int i = 1; i < polygon - 1; i++)
		{
			idx.push_back(0);
			idx.push_back(i + 1);
			idx.push_back(i);
		}

		// ====================================
		// 底面
		// ====================================
		for (int i = 1; i < polygon - 1; i++)
		{
			idx.push_back(polygon);
			idx.push_back(polygon + i);
			idx.push_back(polygon + i + 1);
		}

		// ====================================
		// 側面
		// ====================================
		for (int i = 0; i < polygon; i++)
		{
			int next = i + 1;

			if (next >= polygon)
			{
				next = 0;
			}

			// 天面の頂点番号
			int top1 = i;
			int top2 = next;

			// 底面の頂点番号
			int bottom1 = polygon + i;
			int bottom2 = polygon + next;

			// 1枚目の三角形
			idx.push_back(top1);
			idx.push_back(top2);
			idx.push_back(bottom1);

			// 2枚目の三角形
			idx.push_back(top2);
			idx.push_back(bottom2);
			idx.push_back(bottom1);
		}
	};

	//--- バッファの作成
	MeshBuffer::Description desc = {};
	desc.pVtx = vtx.data();//頂点のデータ
	desc.vtxCount = vtx.size();
	desc.vtxSize = sizeof(Vertex);
	desc.pIdx = idx.data();
	desc.idxCount = idx.size();
	desc.idxSize = sizeof(int);
	desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	m_pCylinder = new MeshBuffer;
	m_pCylinder->Create(desc);
}

void Geometory::MakeSphere()
{
	int Slice;
	int Stack;
	Slice = 32;
	Stack = 32;
	float x;
	float y;
	float z;
	int now;
	int next;
	int nextSlicenow;
	int nextSlicenext;
	float Size;
	Size = 5.0f;
	//--- 頂点の作成
	std::vector<Vertex> vtx(Stack * Slice);
	for (int i = 0; i < (Stack * Slice);i++)
	{
		int SideNumber = i % Slice;
		int HeightNumber = i / Slice;
		float angleA = DirectX::XM_2PI * SideNumber / Slice;
		float angleB = DirectX::XM_PI * HeightNumber / (Stack - 1);

		//UV計算
		float u = static_cast<float>(SideNumber) / Slice;
		float v = static_cast<float>(HeightNumber) / Stack;
		// 球の頂点座標
		x = sinf(angleB) * cosf(angleA) * Size;
		y = cosf(angleB) * Size;
		z = sinf(angleB) * sinf(angleA) * Size;

		// 頂点配列に保存
		vtx[i] = { {x, y, z}, {u, v} };
	}
	//--- インデックスの作成
	std::vector<int> idx;
	for (int i = 1;i < (Stack * (Slice - 1));i++)
	{
		now = i - 1;
		next = i;
		nextSlicenow = (i - 1) + Stack;
		nextSlicenext = i + Stack;
		idx.push_back(now);
		idx.push_back(nextSlicenow);
		idx.push_back(next);

		idx.push_back(next);
		idx.push_back(nextSlicenow);
		idx.push_back(nextSlicenext);


	}
	// バッファの作成
	MeshBuffer::Description desc = {};
	desc.pVtx = vtx.data();//頂点のデータ
	desc.vtxCount = vtx.size();
	desc.vtxSize = sizeof(Vertex);
	desc.pIdx = idx.data();
	desc.idxCount = idx.size();
	desc.idxSize = sizeof(int);
	desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	m_pSphere = new MeshBuffer;
	m_pSphere->Create(desc);
}