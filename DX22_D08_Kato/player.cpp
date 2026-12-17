//＝＝＝インクルード＝＝＝
#include "Player.h"
#include "Geometory.h"
#include "Defines.h"
#include "ShaderList.h"
#include "Input.h"
#include <cfloat>
#include <cmath>
#include <algorithm>
#include "SceneManeger.h"

//＝＝＝列挙型＝＝＝
// 発射ステート
enum eShotStep
{
	SHOT_IDLE = 0,
	SHOT_ANGLE,
	SHOT_POWER,
	SHOT_SHOT,
	SHOT_MOVE,
};



//==================================================
// コンストラクタ・デストラクタ
//==================================================

// コンストラクタ
Player::Player()
	: m_shotStep(1)
	, m_replayState(REPLAY_PLAY)

	// 物理情報
	, m_pos(0.0f, 0.0f, 0.0f)
	, m_startpos(0.0f,0.0f,0.0f)
	, m_hitpos(0.0f, 0.0f, 0.0f)
	, m_move(0.0f, 0.0f, 0.0f)
	, m_oldmove(0.0f, 0.0f, 0.0f)
	, m_rotate(0.0f, 0.0f, 0.0f)
	, m_collision{}
	, m_isStop(false)
	, m_isHit(false)
	, m_flyFrame(0)
	, m_totalFrame(0)

	// 発射情報
	, basePos(0.0f, 0.0f, 0.0f)
	, m_angle(0.0f)
	, m_shotPower(0.0f)
	, m_rotateset(0.0f)
	, m_time(0.0f)
	, plus(false)

	// 描画情報
	, m_pModel(nullptr)
	, m_tilt(0.0f)
	, m_idleAnime(Model::ANIME_NONE)
	, m_chargeAnime(Model::ANIME_NONE)
	, m_arrowBody{}
	, m_arrowHead{}
	, m_pLandingCircle(nullptr)
	, m_cRotate(0.0f, 0.0f, 0.0f)

	// 外部参照
	, m_Maneger(nullptr)
	, m_pCamera(nullptr)
	, m_pGamePad(nullptr)
	,m_Replay(false)
{
	m_pModel = new Model();

	// 予測線の途中に使用するモデル
	LoadPredictModel(m_arrowBody, "Assets/Model/Arrow/yajirusi_2.fbx");

	// 予測線の終端に使用するモデル
	LoadPredictModel(m_arrowHead, "Assets/Model/Arrow/yajirusi_2.fbx");

	if (!m_pModel->Load("Assets/Model/Player/Hero_IDL.fbx",1.0f,Model::None))
	{
		MessageBoxA(NULL, "error","player model failed", MB_OK);
	}
	else
	{
		// 待機アニメーション読み込み
		m_idleAnime = m_pModel->AddAnimation("Assets/Model/Player/Hero_IDL.fbx");

		// チャージアニメーション読み込み
		m_chargeAnime = m_pModel->AddAnimation("Assets/Model/Player/Hero_charge.fbx");

		// 読み込み失敗確認
		if (m_idleAnime == Model::ANIME_NONE)
		{
			MessageBoxA(NULL, "Hero_IDL.fbx","Animation Load Error", MB_OK);
		}

		if (m_chargeAnime == Model::ANIME_NONE)
		{
			MessageBoxA(NULL, "Hero_charge.fbx","Animation Load Error", MB_OK);
		}

		// 待機アニメーションをループ再生
		if (m_idleAnime != Model::ANIME_NONE)
		{
			m_pModel->Play(m_idleAnime, true);
			m_pModel->Step(0.0f);
		}
	}

	m_startpos = m_pos;


	// 着地点のサークルモデル
	m_pLandingCircle = new Model();

	if (!m_pLandingCircle->Load("Assets/Model/Arrow/Jump_point.fbx", 0.3f, Model::None))
	{
		MessageBox(NULL, "circle model failed","Model Error", MB_OK);
	}
}

// デストラクタ
Player::~Player()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}

	if (m_arrowBody.model)
	{
		delete m_arrowBody.model;
		m_arrowBody.model = nullptr;
	}

	if (m_arrowHead.model)
	{
		delete m_arrowHead.model;
		m_arrowHead.model = nullptr;
	}
	if (m_pLandingCircle)
	{
		delete m_pLandingCircle;
		m_pLandingCircle = nullptr;
	}
}

//==================================================
// 基本処理
//==================================================

// 初期化処理
void Player::initialize()
{
	SetPos(0.0f, 4.3f, -6.0f);
	m_startpos = m_pos;
	m_hitpos = { 0.0f, 1.0f, 0.0f };
	m_move = { 0.0f, 0.0f, 0.0f };
	m_oldmove = { 0.0f, 0.0f, 0.0f };
	m_rotate = { 0.0f, 0.0f, 0.0f };
	basePos = { 0.0f, 0.0f, 0.0f };
	m_tilt = 0.0f;
	m_angle = 20.0f;
	m_time = 0.0f;
	m_isStop = true;
	m_isHit = false;
	m_shotStep = SHOT_ANGLE;
	m_shotPower = 0.0f;
	plus = true;
	m_collision = { { 0.0f,4.5f,-6.0f },{ 1.0f,1.0f,1.0f } };
	m_rotateset = 0.0f;
	m_flyFrame = 0;
	m_totalFrame = 1;
	m_Replay = false;
}

// 更新処理
void Player::Update()
{
	m_cRotate.y += 0.1;
	//カメラが設定されていない場合は処理しない
	if (!m_pCamera) { return; }

	switch (m_shotStep)
	{
	case SHOT_IDLE:		UpdateIdle();	 break;
	case SHOT_ANGLE:	UpdateAngle();	 break;
	case SHOT_POWER:	UpdatePower(); break;
	case SHOT_SHOT:		UpdateShot(); break;
	case SHOT_MOVE:		UpdateMove(); break;
	}

	// アニメーション更新
	UpdateAnimation();
}

// 描画処理
void Player::Draw()
{
	bool m_Anime = m_Maneger->GetAnime();
	if (m_pModel)
	{
		//モデル表示するためのワールド行列を計算
		DirectX::XMFLOAT4X4 fWorld;
		DirectX::XMMATRIX World;
		//変換行列の計算
		DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
		DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(m_rotate.x));
		DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(m_rotate.y));
		DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(m_rotate.z));
		DirectX::XMMATRIX R = Rx * Ry * Rz; //回転行列のみをかけ合わせて格納
		DirectX::XMMATRIX Tilt = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(m_tilt));

		R = Tilt * R;//プレイヤーを基準に傾ける

		DirectX::XMMATRIX S = DirectX::XMMatrixScaling(0.15f, 0.15f, 0.15f);
		World = S * R * T;
		World = DirectX::XMMatrixTranspose(World);
		DirectX::XMStoreFloat4x4(&fWorld, World);

		//シェーダーに必要なデータを設定
		ShaderList::SetWorld(fWorld);

		//モデルに使用する各種シェーダーを設定
		m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_ANIME));
		m_pModel->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

		// メッシュ別にモデルを描画
		for (unsigned int i = 0;
			i < m_pModel->GetMeshNum(); ++i)
		{
			using namespace DirectX;

			const Model::Mesh* mesh =
				m_pModel->GetMesh(i);

			if (mesh == nullptr)
			{
				continue;
			}

			// ボーン行列
			XMFLOAT4X4 bones[200];

			// 単位行列で初期化
			for (int j = 0; j < 200; ++j)
			{
				XMStoreFloat4x4(
					&bones[j],
					XMMatrixIdentity()
				);
			}

			// ボーン行列を計算
			for (unsigned int j = 0;
				j < mesh->bones.size() && j < 200;
				++j)
			{
				const Model::Bone& bone =
					mesh->bones[j];

				XMMATRIX mat =
					bone.invOffset *
					m_pModel->GetBone(bone.index);

				XMStoreFloat4x4(
					&bones[j],
					XMMatrixTranspose(mat)
				);
			}

			// ボーン情報をシェーダーに渡す
			ShaderList::SetBones(bones);

			// マテリアル取得
			const Model::Material* material =
				m_pModel->GetMaterial(mesh->materialID);

			if (material == nullptr)
			{
				continue;
			}

			ShaderList::SetMaterial(*material);

			// アニメーション付きモデルを描画
			m_pModel->Draw(i);
		}

#ifdef _DEBUG
		Collision::Draw(m_collision, DirectX::XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f));
#endif
	}

	DirectX::XMMATRIX bT = DirectX::XMMatrixTranslation(basePos.x, basePos.y, basePos.z);
	DirectX::XMMATRIX bRx = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(m_rotate.x));
	DirectX::XMMATRIX bRy = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(m_rotate.y));
	DirectX::XMMATRIX bRz = DirectX::XMMatrixRotationZ(DirectX::XMConvertToRadians(m_rotate.z));
	DirectX::XMMATRIX bR = bRx * bRy * bRz; //回転行列のみをかけ合わせて格納
	DirectX::XMMATRIX bS = DirectX::XMMatrixScaling(0.4f, 0.4f, 0.4f);
	DirectX::XMMATRIX bmat = bS * bR * bT;

	//変換行列をGPUに渡すための前処理
	bmat = DirectX::XMMatrixTranspose(bmat);
	DirectX::XMFLOAT4X4 fbMat;
	DirectX::XMStoreFloat4x4(&fbMat, bmat);

	//描画処理
	Geometory::SetWorld(fbMat);

	if (m_shotStep == SHOT_ANGLE)
	{

			if (m_Anime == false)
			{
			MaxDrawPrediction();
			DrawLandingCircle(MAX_POWER_PLAYER);
		}
	}

	if (m_shotStep == SHOT_POWER)
	{
		DrawPrediction();
	}
}

//==================================================
// 固有処理
//==================================================

// 接触処理
void Player::Hit()
{
	m_isHit = true;

	m_hitpos = m_pos;
}

// トランポリンによる反発処理
bool Player::Bounce(
	const Collision::Box& trampoline,
	const DirectX::XMFLOAT3& oldPos)
{
	// 発射後のみ反応する
	if (m_shotStep != SHOT_MOVE)
	{
		return false;
	}

	// 落下中のみ反応する
	if (m_pos.y >= oldPos.y)
	{
		return false;
	}

	// トランポリンの上面
	float top = trampoline.center.y
		+ trampoline.size.y * 0.5f;

	// プレイヤーの高さの半分
	float halfHeight = m_collision.size.y * 0.5f;

	// 現在と移動前の底面
	float bottom = m_pos.y - halfHeight;
	float oldBottom = oldPos.y - halfHeight;

	// 上面を通過したか判定
	if (oldBottom < top || bottom > top)
	{
		return false;
	}

	// XZ方向の距離
	float dx = fabsf(m_pos.x - trampoline.center.x);
	float dz = fabsf(m_pos.z - trampoline.center.z);

	float width =
		(m_collision.size.x + trampoline.size.x) * 0.5f;

	float depth =
		(m_collision.size.z + trampoline.size.z) * 0.5f;

	// 範囲外なら反応しない
	if (dx > width || dz > depth)
	{
		return false;
	}

	// トランポリンの上に座標を補正
	m_pos.y = top + halfHeight;

	// 地面判定で消された移動量を復元
	if (m_isHit)
	{
		m_move.x = m_oldmove.x;
		m_move.z = m_oldmove.z;
	}

	// 最初の発射パワーの半分で跳ねる
	m_move.y = m_shotPower * 0.5f;

	// 停止状態を解除
	m_isHit = false;
	m_isStop = false;
	m_shotStep = SHOT_MOVE;

	// 当たり判定の更新
	m_collision.center = m_pos;

	return true;
}

// 消火栓による移動方向の変更
bool Player::ChangeDirection(float angle)
{
	// 移動中のみ方向転換
	if (m_shotStep != SHOT_MOVE ||
		m_isHit || m_isStop)
	{
		return false;
	}

	using namespace DirectX;

	// 現在の水平方向の速度を取得
	float speed = sqrtf(
		m_move.x * m_move.x +
		m_move.z * m_move.z
	);

	if (speed < 0.000001f)
	{
		return false;
	}

	// 水の噴出角度
	float rad = XMConvertToRadians(angle);

	// 水の噴出方向に移動量を変更
	m_move.x = sinf(rad) * speed;
	m_move.z = cosf(rad) * speed;

	// 上下方向の速度は変更しない

	m_oldmove = m_move;

	// プレイヤーモデルも水の方向を向く
	m_rotate.y = angle;

	return true;
}

void Player::Replay(float x,float y,float z)
{
	m_Replay = true;
	m_pos = { x,y,z };
	m_shotStep = SHOT_MOVE;
	m_isHit = false;
	m_move = GetShotVelocity(m_shotPower);

}

//==================================================
// 発射ステート別更新処理
//==================================================

// 発射ステート別更新：待機
void Player::UpdateIdle()
{
	if (IsKeyTrigger(VK_SPACE)) m_shotStep = SHOT_ANGLE;
	if (m_pGamePad && m_pGamePad->IsTrigger(GamePad::Button_A)) m_shotStep = SHOT_ANGLE;
}

// 発射ステート別更新：角度調整
void Player::UpdateAngle()
{
	if (m_pGamePad)
	{
		LONG Y = m_pGamePad->GetLeftStickY();

		const float rotateSpeed = 3.0f / FPS;

		const LONG deadZone = 20000;  // デッドゾーンの範囲

		if (Y > -deadZone && Y < deadZone)
		{
			Y = 0;
		}
		m_angle -= static_cast<float>(Y) * 0.0001f; // Yの値に応じて角度を更新

		if (m_angle > 90.0f)//90°以上にはならない
			m_angle = 90.0f;

		if (m_angle < 0.0f)//0°以下にはならない
			m_angle = 0.0f;
	}
	if (m_Maneger && m_Maneger->GetScene() == ShotMode)
	{
		if (IsKeyTrigger(VK_SPACE))
		{
			m_shotStep = SHOT_POWER;
			m_time = 0.0f;
		}

		if (m_pGamePad && m_pGamePad->IsTrigger(GamePad::Button_A))
		{
			m_shotStep = SHOT_POWER;
			m_time = 0.0f;
		}
	}
	//if (IsKeyTrigger(VK_BACK)) m_shotStep = SHOT_IDLE;
	if (m_pGamePad && m_pGamePad->IsTrigger(GamePad::Button_B)) m_shotStep = SHOT_SHOT;

	if (IsKeyPress('A'))//Aキーで左に回転
	{
		m_rotateset -= 0.01f;
	}
	if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_LB))
	{
		m_rotateset -= 0.01f;
	}

	if (IsKeyPress('D'))//Dキーで右に回転
	{
		m_rotateset += 0.01f;
	}
	if (m_pGamePad && m_pGamePad->IsPressed(GamePad::Button_RB))
	{
		m_rotateset += 0.01f;
	}

	if (IsKeyPress('W'))//Wキーで上を向く
	{
		m_angle += 1.0f;
		if (m_angle > 90.0f)//90°以上にはならない
			m_angle = 90.0f;
	}

	if (IsKeyPress('S'))//Sキーで下を向く
	{
		m_angle -= 1.0f;
		if (m_angle < 0.0f)//0°以下にはならない
			m_angle = 0.0f;
	}

	if (m_pGamePad && !IsKeyPress('A') && !IsKeyPress('D')  )
	{
		if (!m_pGamePad->IsPressed(GamePad::Button_LB) && !m_pGamePad->IsPressed(GamePad::Button_RB))
		{
			m_rotateset = 0.0f;
		}
	}
	else if (!IsKeyPress('A') && !IsKeyPress('D') ) m_rotateset = 0.0f;

	m_rotate.y += m_rotateset;
	if (m_rotate.y < -90.0f)//-90°よりは下がらない
		m_rotate.y = -90.0f;
	if (m_rotate.y > 90.0f)//90°以上にはならない
		m_rotate.y = 90.0f;

	//極座標の球
	basePos.x = (m_pos.x + sinf(DirectX::XMConvertToRadians(90.0f - m_angle)) * cosf(DirectX::XMConvertToRadians(m_rotate.y + 90.0f)) * 2.0f) * -1;
	basePos.y = m_pos.y + cosf(DirectX::XMConvertToRadians(90.0f - m_angle)) * 2.0f;
	basePos.z = m_pos.z + sinf(DirectX::XMConvertToRadians(90.0f - m_angle)) * sinf(DirectX::XMConvertToRadians(m_rotate.y + 90.0f)) * 2.0f;
}

// 発射ステート別更新：パワー調整
void Player::UpdatePower()
{
	if (IsKeyTrigger(VK_SPACE)) m_shotStep = SHOT_SHOT;
	if (m_pGamePad && m_pGamePad->IsTrigger(GamePad::Button_A)) m_shotStep = SHOT_SHOT;
	if (IsKeyTrigger(VK_BACK)) m_shotStep = SHOT_ANGLE;
	if (m_pGamePad && m_pGamePad->IsTrigger(GamePad::Button_B)) m_shotStep = SHOT_ANGLE;

	if (plus)	m_time++;
	else		m_time--;
	if (m_time > 60.0f)
	{
		plus = false;
	}
	if (m_time < 0.0f)
	{
		plus = true;
	}

	m_shotPower = (m_time / 15.0f) + 1.0f;//固定パワー１０＋ゲージ(一秒でマックス)の2倍

}

// 発射ステート別更新：発射
void Player::UpdateShot()
{
	// 発射速度を計算
	m_move = GetShotVelocity(m_shotPower);

	//打ち出し後の情報を設定
	m_isStop = false;		//移動するので停止状態解除
	m_isHit = false;		//飛ぶので一旦地面から離れたとみなす
	m_shotStep = SHOT_MOVE;	//ステートの変更
}

// 発射ステート別更新：移動
void Player::UpdateMove()
{
	if (!m_isHit)
	{
		if (!m_Replay)
		{
			static float correction = 1.0f;

			// 過去移動量を保存
			m_oldmove = m_move;

			//==================================================
			// 風の影響
			//==================================================
			if (m_pWind)
			{
				const auto wind = m_pWind->GetAcceleration();

				m_move.x += wind.x * 0.1f * correction;
				m_move.z += wind.z * 0.1f * correction;
			}

			// 重力
			m_move.y -= GRAVITY * 0.1 * correction;

			// 移動処理
			m_pos.x += m_move.x / 10.0f * correction;
			m_pos.y += m_move.y / 10.0f * correction;
			m_pos.z += m_move.z / 10.0f * correction;

			// 上昇・下降時のプレイヤーの傾き
			if (m_move.y > 0.0f)
			{
				if (!(m_move.y < 0.2f && m_move.y > -0.5f))
					m_tilt = 90.0f - m_angle;
			}
			else
			{
				if (!(m_move.y < 0.2f && m_move.y > -0.5f))
					m_tilt = m_angle - 90.0f;
			}

			correction = 1.0f;//リプレイ中でなければ速度を戻す

			// 放物線の頂点付近での回転処理
			static int mostangle = 360 - ((90 - m_angle) * 2);
			static float min = -0.3f;
			static float max = 0.2f;

			if (m_move.y < max && m_move.y > min)
			{
				correction *= 0.2f;

				m_tilt += (float)mostangle /
					((max - min) / (GRAVITY * 0.1 * correction));
			}
		}
		else
		{
			if (m_replayState == REPLAY_PLAY)
			{
				static float correction = 0.6f;

				// 過去移動量を保存
				m_oldmove = m_move;

				//==================================================
				// 風の影響
				//==================================================
				if (m_pWind)
				{
					const auto wind = m_pWind->GetAcceleration();

					m_move.x += wind.x * 0.1f * correction;
					m_move.z += wind.z * 0.1f * correction;
				}

				// 重力
				m_move.y -= GRAVITY * 0.1 * correction;

				// 移動処理
				m_pos.x += m_move.x / 10.0f * correction;
				m_pos.y += m_move.y / 10.0f * correction;
				m_pos.z += m_move.z / 10.0f * correction;

				// 上昇・下降時のプレイヤーの傾き
				if (m_move.y > 0.0f)
				{
					if (!(m_move.y < 0.2f && m_move.y > -0.5f))
						m_tilt = 90.0f - m_angle;
				}
				else
				{
					if (!(m_move.y < 0.2f && m_move.y > -0.5f))
						m_tilt = m_angle - 90.0f;
				}

				correction = 0.6f;//リプレイ中なら常に6割

				// 放物線の頂点付近での回転処理
				static int mostangle = 360 - ((90 - m_angle) * 2);
				static float min = -0.3f;
				static float max = 0.2f;

				if (m_move.y < max && m_move.y > min)
				{
					correction *= 0.2f;

					m_tilt += (float)mostangle /
						((max - min) / (GRAVITY * 0.1 * correction));
				}
			}
			else if (m_replayState == REPLAY_FASTFORWARD)
			{
				if (m_pos.x != m_hitpos.x && m_pos.y != m_hitpos.y && m_pos.z != m_hitpos.z)
				{
					static float correction = 1.5f;

					// 過去移動量を保存
					m_oldmove = m_move;

					//==================================================
					// 風の影響
					//==================================================
					if (m_pWind)
					{
						const auto wind = m_pWind->GetAcceleration();

						m_move.x += wind.x * 0.1f * correction;
						m_move.z += wind.z * 0.1f * correction;
					}

					// 重力
					m_move.y -= GRAVITY * 0.1 * correction;

					// 移動処理
					m_pos.x += m_move.x / 10.0f * correction;
					m_pos.y += m_move.y / 10.0f * correction;
					m_pos.z += m_move.z / 10.0f * correction;

					// 上昇・下降時のプレイヤーの傾き
					if (m_move.y > 0.0f)
					{
						if (!(m_move.y < 0.2f && m_move.y > -0.5f))
							m_tilt = 90.0f - m_angle;
					}
					else
					{
						if (!(m_move.y < 0.2f && m_move.y > -0.5f))
							m_tilt = m_angle - 90.0f;
					}

					correction = 1.5f;

					// 放物線の頂点付近での回転処理
					static int mostangle = 360 - ((90 - m_angle) * 2);
					static float min = -0.3f;
					static float max = 0.2f;

					if (m_move.y < max && m_move.y > min)
					{
						correction *= 0.2f;

						m_tilt += (float)mostangle /
							((max - min) / (GRAVITY * 0.1 * correction));
					}
				}
			}
			else if (m_replayState == REPLAY_REWIND)
			{
				if (m_pos.x != m_startpos.x && m_pos.y != m_startpos.y && m_pos.z != m_startpos.z)
				{
					static float correction = 1.5f;

					// 過去移動量を保存
					m_oldmove = m_move;

					//==================================================
					// 風の影響
					//==================================================
					if (m_pWind)
					{
						const auto wind = m_pWind->GetAcceleration();

						m_move.x -= wind.x * 0.1f * correction;
						m_move.z -= wind.z * 0.1f * correction;
					}

					// 重力
					m_move.y += GRAVITY * 0.1 * correction;

					// 移動処理
					m_pos.x -= m_move.x / 10.0f * correction;
					m_pos.y -= m_move.y / 10.0f * correction;
					m_pos.z -= m_move.z / 10.0f * correction;

					// 上昇・下降時のプレイヤーの傾き
					if (m_move.y > 0.0f)
					{
						if (!(m_move.y < 0.2f && m_move.y > -0.5f))
							m_tilt = 90.0f - m_angle;
					}
					else
					{
						if (!(m_move.y < 0.2f && m_move.y > -0.5f))
							m_tilt = m_angle - 90.0f;
					}

					correction = 1.5f;

					// 放物線の頂点付近での回転処理
					static int mostangle = 360 - ((90 - m_angle) * 2);
					static float min = -0.3f;
					static float max = 0.2f;

					if (m_move.y < max && m_move.y > min)
					{
						correction *= 0.2f;

						m_tilt -= (float)mostangle /
							((max - min) / (GRAVITY * 0.1 * correction));
					}
				}
			}



		}
	}

	// 地面接触判定
	if (m_pos.y < 0.0f)
	{
		m_pos.y = 0.0f;

		m_move = { 0.0f, 0.0f, 0.0f };
		Hit();
	}

	// 当たり判定の位置を更新
	m_collision.center = m_pos;

	//// キーボードによるリセット
	//if (IsKeyTrigger(VK_ESCAPE))
	//{
	//	Player::initialize();
	//}

	// ゲームパッドによるリセット
	if (m_pGamePad &&
		m_pGamePad->IsTrigger(GamePad::Button_Start))
	{
		Player::initialize();
	}
}

//==================================================
// 予測軌道描画処理
//==================================================

// 通常の予測軌道の描画
void Player::DrawPrediction()
{
	float power = m_shotPower;

	if (m_shotPower == SHOT_ANGLE)
	{
		power = 2.0f;
	}

	// 放物線上の座標を取得
	const auto points = CalculatePredictionPoints(power);

	// 予測線の色
	const DirectX::XMFLOAT4 color(
		1.0f,
		0.0f,
		1.0f,
		1.0f
	);

	DrawPredictModel(points, color);
}

// 最大パワーによる予測軌道の描画
void Player::MaxDrawPrediction()
{
	// 放物線上の座標を取得
	const auto points = CalculatePredictionPoints(MAX_POWER_PLAYER, true);

	// 予測線の色（水色）
	const DirectX::XMFLOAT4 Color(
		0.0f,
		1.0f,
		0.0f,
		1.0f
	);

	DrawPredictModel(points, Color);
}

//==================================================
// セッター
//==================================================

// 座標の設定
void Player::SetPos(float x, float y, float z)
{
	m_pos.x = x;
	m_pos.y = y;
	m_pos.z = z;
}

// シーンマネージャーの設定
void Player::SetSceneManeger(SceneManeger* manager)
{
	m_Maneger = manager;
}

// カメラの設定
void Player::SetCamera(Camera* pCamera)
{
	m_pCamera = pCamera;
}

// ゲームパッドの設定
void Player::SetGamePad(GamePad* pGamePad)
{
	m_pGamePad = pGamePad;
}

// 風の設定
void Player::SetWind(const Wind* pWind)
{
	m_pWind = pWind;
}

//==================================================
// ゲッター
//==================================================

// 発射ステートの取得
int Player::GetScene() const
{
	return m_shotStep;
}

// 移動量の取得
DirectX::XMFLOAT3 Player::GetVelocity() const
{
	return m_move;
}

// 飛行フレームの進行割合の取得
float Player::GetflyLength()
{
	if (m_totalFrame <= 0)
	{
		return 0.0f;
	}

	float t = static_cast<float>(m_flyFrame) / m_totalFrame;

	if (t > 1.0f)
	{
		t = 1.0f;
	}
	return t;
}

// カメラ用予測軌道座標の取得
std::vector<DirectX::XMFLOAT3> Player::GetCameraPredictionPoints() const
{
	// 角度調整中以外は取得しない
	if (m_shotStep != SHOT_ANGLE)
	{
		return {};
	}

	// 最大予測線を取得
	return CalculatePredictionPoints(MAX_POWER_PLAYER, true);
}

//==================================================
// 判定処理
//==================================================

// 移動ステート判定
bool Player::IsFlying() const
{
	return m_shotStep == SHOT_MOVE;
}

// 発射前のステート判定
bool Player::IsAiming() const
{
	return m_shotStep == SHOT_IDLE ||
		m_shotStep == SHOT_ANGLE ||
		m_shotStep == SHOT_POWER;
}

// 角度調整中判定
bool Player::IsAngleAdjusting() const
{
	return m_shotStep == SHOT_ANGLE;
}

// 接触判定
bool Player::GetHit()
{
	return m_isHit;
}

bool Player::GetReplay()
{
	return m_Replay;
}

//==================================================
// 読み込み処理
//==================================================

// 予測線用モデルの読み込み
void Player::LoadPredictModel(PredictArrow& arrow, const char* path)
{
	arrow.model = new Model();

	if (!arrow.model->Load(path, 1.5f, Model::None))
	{
		MessageBox(NULL, "Failed to load arrow model",
			"Model Error",
			MB_OK);

		delete arrow.model;
		arrow.model = nullptr;
		return;
	}

	//FLT_MAX(Float型で表せる最大値を表す)
	float minX = FLT_MAX;
	float minY = FLT_MAX;
	float minZ = FLT_MAX;

	float maxX = -FLT_MAX;
	float maxY = -FLT_MAX;
	float maxZ = -FLT_MAX;

	//モデル全体の頂点座標を調べる
	for (unsigned i = 0; i < arrow.model->GetMeshNum(); ++i)
	{
		const Model::Mesh* mesh = arrow.model->GetMesh(i);

		if (!mesh)
		{
			continue;
		}

		for (const auto& vertex : mesh->vertices)
		{
			const auto& p = vertex.pos;

			if (p.x < minX) minX = p.x;
			if (p.y < minY) minY = p.y;
			if (p.z < minZ) minZ = p.z;

			if (p.x > maxX) maxX = p.x;
			if (p.y > maxY) maxY = p.y;
			if (p.z > maxZ) maxZ = p.z;
		}
	}
	if (minY == FLT_MAX || maxY - minY < 0.0001f)
	{
		delete arrow.model;
		arrow.model = nullptr;
		return;
	}

	arrow.minY = minY;
	arrow.maxY = maxY;

	arrow.centerX = (minX + maxX) * 0.5f;
	arrow.centerZ = (minZ + maxZ) * 0.5f;
}

//==================================================
// 内部更新処理
//==================================================

// アニメーションの更新
void Player::UpdateAnimation()
{
	if (m_pModel == nullptr)
	{
		return;
	}

	Model::AnimeNo nextAnime = m_idleAnime;

	bool isLoop = true;

	switch (m_shotStep)
	{
	case SHOT_IDLE:
	case SHOT_ANGLE:

		// 待機アニメーション
		nextAnime = m_idleAnime;
		isLoop = true;
		break;

	case SHOT_POWER:

		// チャージアニメーション
		nextAnime = m_chargeAnime;
		isLoop = false;
		break;

	case SHOT_SHOT:
	case SHOT_MOVE:

		// 発射・飛行中は停止
		return;
	}

	if (nextAnime == Model::ANIME_NONE)
	{
		return;
	}

	// アニメーションが変わった時だけ再生
	if (m_pModel->GetPlayNo() != nextAnime)
	{
		m_pModel->Play(nextAnime, isLoop, 1.0f);
	}
	// チャージアニメーションの後半だけループ
	if (m_shotStep == SHOT_POWER)
	{
		const Model::Animation* anime =
			m_pModel->GetAnimation(m_chargeAnime);

		if (anime && anime->totalTime > 0.0f)
		{
			// ループ開始位置
			float loopStart = anime->totalTime * 0.65f;

			// ループ終了位置
			float loopEnd = anime->totalTime * 0.95f;

			// 終了位置まで進んだら開始位置に戻す
			if (anime->nowTime >= loopEnd)
			{
				m_pModel->SetAnimationTime(
					m_chargeAnime,
					loopStart
				);
			}
		}
	}
	// アニメーション更新
	m_pModel->Step(1.0f / 60.0f);
}

// 当たり判定の更新（未実装）
void Player::UpdateCollision()
{
}

//==================================================
// 内部描画処理
//==================================================

// 予測軌道モデルの描画
void Player::DrawPredictModel(const std::vector<DirectX::XMFLOAT3>& points, const DirectX::XMFLOAT4& color)
{

	using namespace DirectX;
	if (points.size() < 2)
		return;

	if (!m_arrowBody.model || !m_arrowHead.model)
		return;

	// 各予測点までの累積距離を計算
	std::vector<float> distances(points.size(), 0.0f);

	for (std::size_t i = 1; i < points.size(); ++i)
	{
		float dx = points[i].x - points[i - 1].x;
		float dy = points[i].y - points[i - 1].y;
		float dz = points[i].z - points[i - 1].z;

		float segmentLength = sqrtf(
			dx * dx + dy * dy + dz * dz
		);

		distances[i] = distances[i - 1] + segmentLength;
	}

	float totalLength = distances.back();

	if (totalLength < 0.0001f)
		return;

	// 距離を指定して軌道上の座標を取得
	auto Sample = [&](float distance) -> XMFLOAT3
		{
			if (distance <= 0.0f)
				return points.front();

			if (distance >= totalLength)
				return points.back();

			auto it = std::lower_bound(
				distances.begin() + 1,
				distances.end(),
				distance
			);

			std::size_t next =
				static_cast<std::size_t>(it - distances.begin());

			std::size_t prev = next - 1;

			float length = distances[next] - distances[prev];

			if (length < 0.000001f)
				return points[next];

			float t = (distance - distances[prev]) / length;

			XMFLOAT3 p;

			p.x = points[prev].x +
				(points[next].x - points[prev].x) * t;

			p.y = points[prev].y +
				(points[next].y - points[prev].y) * t;

			p.z = points[prev].z +
				(points[next].z - points[prev].z) * t;

			return p;
		};

	// --------------------------
	// 配置設定
	// --------------------------

	// 途中の矢印を配置する間隔
	constexpr float spacing = 0.85f;

	// 各モデルが間隔の何割を占めるか
	constexpr float lengthRate = 0.80f;

	// 終端モデルに確保する長さ
	constexpr float headLength = 1.0f;

	float actualHeadLength = headLength;

	if (actualHeadLength > totalLength)
		actualHeadLength = totalLength;

	// 途中モデルを配置する区間の終わり
	float bodyEnd = totalLength - actualHeadLength;

	// --------------------------
	// yajirusi_2 を等間隔配置
	// --------------------------

	for (float d = 0.0f; d < bodyEnd; d += spacing)
	{
		float endDistance = d + spacing * lengthRate;

		if (endDistance > bodyEnd)
			endDistance = bodyEnd;

		if (endDistance - d < 0.05f)
			continue;

		XMFLOAT3 start = Sample(d);
		XMFLOAT3 end = Sample(endDistance);

		DrawArrowPart(
			m_arrowBody,
			start,
			end,
			color
		);
	}

	// --------------------------
	// 最後に yajirusi_1 を1個描画
	// --------------------------

	XMFLOAT3 headStart = Sample(bodyEnd);
	XMFLOAT3 headEnd = points.back();

	DrawArrowPart(
		m_arrowHead,
		headStart,
		headEnd,
		color
	);
}

// 指定区間の矢印モデルの描画
void Player::DrawArrowPart(const PredictArrow& arrow, const DirectX::XMFLOAT3& start, const DirectX::XMFLOAT3& end, const DirectX::XMFLOAT4& color)
{
	if (!arrow.model)
	{
		return;
	}

	DirectX::XMFLOAT3 d = {
		end.x - start.x,
		end.y - start.y,
		end.z - start.z
	};

	float length = sqrtf(
		d.x * d.x +
		d.y * d.y +
		d.z * d.z
	);

	if (length < 0.0001f)
	{
		return;
	}

	//モデルの長さ方向を+Yとする
	DirectX::XMFLOAT3 forward = {
		d.x / length,d.y / length, d.z / length
	};

	float horizontal = sqrtf(forward.x * forward.x + forward.z * forward.z);

	DirectX::XMFLOAT3 right;

	if (horizontal > 0.0001f)
	{
		right = {
			forward.z / horizontal, 0.0f,-forward.x / horizontal
		};
	}
	else
	{
		right = { 1.0f,0.0f,0.0f };
	}

	//3つめの軸
	DirectX::XMVECTOR vRight = DirectX::XMLoadFloat3(&right);
	DirectX::XMVECTOR vForWard = DirectX::XMLoadFloat3(&forward);

	DirectX::XMVECTOR vSide = DirectX::XMVector3Cross(vRight, vForWard);

	DirectX::XMFLOAT3 side;
	DirectX::XMStoreFloat3(&side, vSide);
	DirectX::XMMATRIX R = DirectX::XMMatrixSet(right.x, right.y, right.z, 0.0f, forward.x, forward.y, forward.z, 0.0f,
		side.x, side.y, side.z, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

	//元のモデルのY方向の長さ
	float modelLength = arrow.maxY - arrow.minY;

	// 太さの倍率
	constexpr float widthScale = 0.15f;

	// 区間の長さに合わせてY方向を拡縮
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(
		widthScale,
		length / modelLength,
		widthScale
	);

	// モデルの根元を原点に合わせる
	DirectX::XMMATRIX offset = DirectX::XMMatrixTranslation(
		-arrow.centerX,
		-arrow.minY,
		-arrow.centerZ
	);

	// 配置位置
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
		start.x,
		start.y,
		start.z
	);

	// ワールド行列
	DirectX::XMMATRIX world = offset * S * R * T;

	DirectX::XMFLOAT4X4 fWorld;

	XMStoreFloat4x4(
		&fWorld,
		XMMatrixTranspose(world)
	);

	ShaderList::SetWorld(fWorld);

	// 既存のシェーダーを利用
	arrow.model->SetVertexShader(
		ShaderList::GetVS(ShaderList::VS_WORLD)
	);

	arrow.model->SetPixelShader(
		ShaderList::GetPS(ShaderList::PS_LAMBERT)
	);

	// 各メッシュを描画
	for (unsigned int i = 0;
		i < arrow.model->GetMeshNum(); ++i)
	{
		const Model::Mesh* mesh =
			arrow.model->GetMesh(i);

		if (!mesh)
			continue;

		const Model::Material* src =
			arrow.model->GetMaterial(mesh->materialID);

		if (!src)
			continue;

		Model::Material material = *src;

		// 通常・MAXを色分け
		material.diffuse = color;

		material.ambient = {
			color.x * 0.5f,
			color.y * 0.5f,
			color.z * 0.5f,
			1.0f
		};

		ShaderList::SetMaterial(material);

		arrow.model->Draw(i);
	}
}

// 着地点サークルの描画
void Player::DrawLandingCircle(float power)
{
	using namespace DirectX;

	// モデルが読み込まれていない場合
	if (m_pLandingCircle == nullptr)
	{
		return;
	}

	XMFLOAT3 landingPos;

	// 着地点を取得
	if (!GetLandingPosition(power, landingPos))
	{
		return;
	}

	// サークルの大きさ
	XMMATRIX S = XMMatrixScaling(
		0.5f, 0.3f, 0.5f
	);

	// 着地点に移動
	XMMATRIX T = XMMatrixTranslation(
		landingPos.x,
		landingPos.y,
		landingPos.z
	);
	XMMATRIX R = XMMatrixRotationY(DirectX::XMConvertToRadians(m_cRotate.y));
	// ワールド行列
	XMMATRIX world = S * R * T;

	XMFLOAT4X4 fWorld;

	XMStoreFloat4x4(
		&fWorld,
		XMMatrixTranspose(world)
	);

	ShaderList::SetWorld(fWorld);

	// シェーダーの設定
	m_pLandingCircle->SetVertexShader(
		ShaderList::GetVS(ShaderList::VS_WORLD)
	);

	m_pLandingCircle->SetPixelShader(
		ShaderList::GetPS(ShaderList::PS_LAMBERT)
	);

	// サークルモデルの描画
	for (int i = 0;
		i < m_pLandingCircle->GetMeshNum();
		++i)
	{
		const Model::Mesh* mesh =
			m_pLandingCircle->GetMesh(i);

		if (!mesh)
		{
			continue;
		}

		const Model::Material* src =
			m_pLandingCircle->GetMaterial(
				mesh->materialID
			);

		if (!src)
		{
			continue;
		}

		Model::Material material = *src;

		ShaderList::SetMaterial(material);

		m_pLandingCircle->Draw(i);
	}
}

//==================================================
// 計算処理
//==================================================

// 発射時の初速度の計算
DirectX::XMFLOAT3 Player::GetShotVelocity(float power) const
{
	using namespace DirectX;

	XMVECTOR start = XMLoadFloat3(&m_pos);
	XMVECTOR target = XMLoadFloat3(&basePos);
	XMVECTOR direction = XMVectorSubtract(target, start);

	if (XMVectorGetX(XMVector3LengthSq(direction)) < 0.000001f)
		return XMFLOAT3(0.0f, 0.0f, 0.0f);

	direction = XMVectorScale(XMVector3Normalize(direction), power);
	XMFLOAT3 velocity;
	XMStoreFloat3(&velocity, direction);
	return velocity;
}

// 予測軌道上の座標列の計算
std::vector<DirectX::XMFLOAT3> Player::CalculatePredictionPoints(float power,bool toLanding) const
{
	using namespace DirectX;

	std::vector<XMFLOAT3> points;

	// 角度調整中またはパワー調整中のみ表示
	if (m_shotStep != SHOT_ANGLE &&
		m_shotStep != SHOT_POWER)
	{
		return points;
	}

	// 発射速度を取得
	XMFLOAT3 velocity = GetShotVelocity(power);

	// 速度が0なら処理しない
	if (velocity.x * velocity.x +
		velocity.y * velocity.y +
		velocity.z * velocity.z < 0.000001f)
	{
		return points;
	}

	// 接地面の高さ
	constexpr float groundY = 1.0f;

	// UpdateMove()と同じ移動倍率
	constexpr float delta = 0.1f;

	// 予測線の最大フレーム数
	constexpr int maxPreviewSteps = 80;

	// パワーが強いほど表示する範囲を長くする
	int previewSteps =
		8 + static_cast<int>(power * 6.0f);

	if (previewSteps > maxPreviewSteps)
	{
		previewSteps = maxPreviewSteps;
	}

	// ---------------------------
	// 着地までのフレーム数を調べる
	// ---------------------------

	XMFLOAT3 testPos = m_pos;
	XMFLOAT3 testVel = velocity;

	int landingFrame = -1;

	for (int frame = 1; frame <= 300; ++frame)
	{
		// 重力
		testVel.y -= GRAVITY * delta;

		// 移動
		testPos.x += testVel.x * delta;
		testPos.y += testVel.y * delta;
		testPos.z += testVel.z * delta;

		// 着地判定
		if (testPos.y <= groundY)
		{
			landingFrame = frame;
			break;
		}
	}
	if (toLanding)
	{
		if (landingFrame >= 0)
		{
			previewSteps = landingFrame;
		}
		else
		{
			previewSteps = 300;
		}
	}
	else
	{
		// 通常用：今までどおり着地前の約2/3まで
		if (landingFrame >= 0)
		{
			int beforeLanding =
				(landingFrame - 1) * 2 / 3;

			if (beforeLanding < previewSteps)
			{
				previewSteps = beforeLanding;
			}
		}
	}

	if (previewSteps <= 0)
	{
		return points;
	}

	// ---------------------------
	// 放物線上の座標を生成
	// ---------------------------

	points.reserve(previewSteps + 1);

	XMFLOAT3 pos = m_pos;

	// 最初の座標
	points.push_back(pos);

	for (int i = 0; i < previewSteps; ++i)
	{
		// 重力
		velocity.y -= GRAVITY * delta;

		// 座標更新
		pos.x += velocity.x * delta;
		pos.y += velocity.y * delta;
		pos.z += velocity.z * delta;

		// 接地面に達した場合は終了
		if (pos.y <= groundY)
		{
			break;
		}

		// 予測した座標を保存
		points.push_back(pos);
	}

	return points;
}

// 予測着地点の取得
bool Player::GetLandingPosition(float power, DirectX::XMFLOAT3& landingPos) const
{
	using namespace DirectX;

	// 現在のプレイヤー位置
	XMFLOAT3 pos = m_pos;

	// 発射時の速度
	XMFLOAT3 velocity = GetShotVelocity(power);

	// 速度が0なら計算しない
	float speedSq =
		velocity.x * velocity.x +
		velocity.y * velocity.y +
		velocity.z * velocity.z;

	if (speedSq < 0.000001f)
	{
		return false;
	}

	// プレイヤー中心の着地高さ
	constexpr float groundY = 1.0f;

	// UpdateMove()と同じ移動倍率
	constexpr float delta = 0.1f;

	for (int i = 0; i < 300; ++i)
	{
		// 移動前の座標
		XMFLOAT3 oldPos = pos;

		// 重力を適用
		velocity.y -= GRAVITY * delta;

		// 位置を更新
		pos.x += velocity.x * delta;
		pos.y += velocity.y * delta;
		pos.z += velocity.z * delta;

		// 地面に到達したか
		if (pos.y <= groundY)
		{
			// 地面との交点を補間して求める
			float dy = oldPos.y - pos.y;

			float t = 0.0f;

			if (dy > 0.000001f)
			{
				t = (oldPos.y - groundY) / dy;
			}

			landingPos.x =
				oldPos.x + (pos.x - oldPos.x) * t;

			landingPos.z =
				oldPos.z + (pos.z - oldPos.z) * t;

			// サークルは地面の表面に置く
			landingPos.y = 0.01f;

			return true;
		}
	}

	return false;
}
