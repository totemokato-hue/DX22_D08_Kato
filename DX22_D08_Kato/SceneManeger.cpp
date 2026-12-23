//＝＝＝インクルード＝＝＝
#include "SceneManeger.h"

#include <cstdio>

#include "Wind.h"
#include "GameManager.h"
#include "SceneResult.h"
#include "Ground.h"
#include "Scene.h"
#include "camera.h"
#include "player.h"
#include "ShaderList.h"
#include "PowerGauge.h"
#include "ForcusPoint.h"
#include "TopCamera.h"
#include "CameraDebug.h"
#include "CameraPlayer.h"
#include "CameraFollow.h"
#include "wall.h"
#include "Enemy.h"
#include "GamePad.h"
#include "AnimationCamera.h"
#include "TimeMeter.h"
#include "HitStop.h"
#include "Sprite.h"
#include "Collision.h"
#include <d3d11.h>
#include "SoundManager.h"
#include "RedHouse.h"
#include "Bush.h"
#include "Wood.h"
#include "WoodFence.h"
#include "Siso.h"
#include "Suberidai.h"
#include "UPaul.h"
#include "Paul.h"
#include "BlueCar.h"
#include "RedCar.h"
#include "BrokenBlueCar.h"
#include "Debris.h"
#include "StageManager.h"
#include "StageObject.h"
#include "EditorCamera.h"
#include "StageEditor.h"
#include "StageEditorUI.h"


// コンストラクタ
SceneManeger::SceneManeger()
	: m_pGameManager(nullptr)
	, m_pSceneResult(nullptr)
	, m_pGround(nullptr)
	, m_pCamera(nullptr)
	, m_pPlayer(nullptr)
	, m_pModel(nullptr)
	, fPoint(nullptr)
	, m_tCamera(nullptr)
	, m_pPlayerCamera(nullptr)
	, m_pFollowCamera(nullptr)
	, m_pPowerGauge(nullptr)
	, pUIDepthState(nullptr)
	, m_pWall(nullptr)
	, m_pEnemy(nullptr)
	, m_aCamera(nullptr)
	, m_timeMeter(nullptr)
	, m_AnimeStep(true)
	, m_pTrampoline{}
	, m_pFireHydrant(nullptr)
	, m_pHitStop(nullptr)
	, m_cameraPattern(1)
	, GameClear(false)
	, m_GameClearUI(nullptr)
	, m_GameOverUI(nullptr)
	, m_pStageObject{}
	, m_currentTime(0.0f)
	, m_prevTime(0.0f)
	, m_deltaTime(0.0f)
	,m_pSkyBox(nullptr)
	,m_pWind(nullptr)
	, m_replay(false)
	,SelectNumber(1)
	, m_pDebris(nullptr)
	, m_waitDebris(false)
	,m_debrisCreated(false)
	,DrawContoller(false)
{
}

// デストラクタ
SceneManeger::~SceneManeger()
{
	for (int i = 0;i < 3;i++)
	{
		// トランポリン解放
		if (m_pTrampoline[i])
		{
			delete m_pTrampoline[i];
			m_pTrampoline[i] = nullptr;
		}
	}
	

	// 消火栓解放
	if (m_pFireHydrant)
	{
		delete m_pFireHydrant;
		m_pFireHydrant = nullptr;
	}
}

// 初期化
void SceneManeger::InitManeger()
{
	//==================================================
	// ゲームマネージャー
	//==================================================
	m_pGameManager = new GameManager;

	//==================================================
	// シーン
	//==================================================
	m_pSceneResult = new SceneResult;

	//==================================================
	// 地面
	//==================================================
	m_pGround = new Ground;
	m_pGround->SetPos(0.0f, -0.2f, 7.0f);
	m_pGround->SetScale(0.18f, 0.4f, 0.21f);
	m_pGround->SetRotate(0.0f, 90.0f, 0.0f);


	//==================================================
	// プレイヤー
	//==================================================
	m_pPlayer = new Player;
	m_pPlayer->SetPos(0.0f, 4.3f, -6.0f);
	m_pPlayer->SetSceneManeger(this);
	//==================================================
	// パワーゲージ
	//==================================================
	m_pPowerGauge = new PowerGauge;
	m_pPowerGauge->SetPlayer(m_pPlayer);

	//==================================================
	// 発射前のカメラ
	//==================================================
	m_pPlayerCamera = new CameraPlayer;
	m_pPlayerCamera->SetPlayer(m_pPlayer);
	m_pPlayer->SetCamera(m_pPlayerCamera);

	//==================================================
	// 発射後のカメラ
	//==================================================
	m_pFollowCamera = new CameraFollow;
	m_pFollowCamera->SetPlayer(m_pPlayer);

	// 現在使用するカメラ
	m_pCamera = m_pPlayerCamera;

	//==================================================
	// トップカメラ・注視点
	//==================================================
	m_tCamera = new TopCamera;
	fPoint = new ForcusPoint;

	fPoint->SetCamera(m_tCamera);
	m_tCamera->SetForcus(fPoint);
	m_tCamera->SetPlayer(m_pPlayer);

	//==================================================
	// アニメーションカメラ
	//==================================================
	m_aCamera = new AnimeCamera;
	m_aCamera->SetPlayer(m_pPlayer);

	//==================================================
	// ヒットストップ
	//==================================================
	m_pHitStop = new HitStop();
	m_pFollowCamera->SetHitStop(m_pHitStop);

	//==================================================
	// 壁
	//==================================================
	//m_pWall = new Wall;
	//m_pWall->SetPos(0.0f, 0.0f, 0.0f);
	//m_pWall->SetScale(10.0f, 4.0f, 1.0f);

	//==================================================
	// 敵
	//==================================================
	m_pEnemy = new Enemy;
	m_pEnemy->SetPos(1.0f, 0.0f, 28.0f);
	m_pEnemy->SetScale(0.075f, 0.075f, 0.075f);
	m_aCamera->SetEnemy(m_pEnemy);
	m_pEnemy->SetHitStop(m_pHitStop);

	//==================================================
	// スカイボックス
	//==================================================

	m_pSkyBox = new SkyBox;
	m_pSkyBox->SetPos(0.0f, 0.0f, 0.0f);
	m_pSkyBox->SetScale(60.0f, 60.0f, 60.0f);
	//==================================================
	// ステージオブジェクト
	//==================================================

	m_pStageManager = new StageManager();

	// ステージデータ読み込み
	if (m_pStageManager->Load("Assets/Stage/Stage1.csv"))
	{
		const auto& objects = m_pStageManager->GetObjects();

		// 配列の最大数を超えていないか確認
		if (objects.size() <= max_object)
		{
			// オブジェクト生成
			for (size_t i = 0; i < objects.size(); i++)
			{
				m_pStageObject[i] =
					m_pStageManager->CreateObject(objects[i]);
			}
		}
		else
		{
			MessageBoxA(
				NULL,
				"ステージオブジェクトの最大数を超えています",
				"Stage Error",
				MB_OK | MB_ICONERROR
			);
		}
	}
	else
	{
		MessageBoxA(
			NULL,
			m_pStageManager->GetError().c_str(),
			"Stage Error",
			MB_OK | MB_ICONERROR
		);
	}





	//破片
	m_pDebris = new CDebris();






	//==================================================
	// 時間ゲージ
	//==================================================
	m_timeMeter = new TimeMeter;
	m_timeMeter->Init(30.0f);
	// 開始演出が終わるまで待機

	//==================================================
	// ギミック
	//==================================================

	// トランポリン
	m_pTrampoline[0] = new Gimmick(Gimmick::TRAMPOLINE);
	m_pTrampoline[0]->SetPos(-1.0f, 0.5f, 16.0f);
	m_pTrampoline[0]->SetModelScale(0.2f, 0.3f, 0.2f);
	m_pTrampoline[1] = new Gimmick(Gimmick::TRAMPOLINE);
	m_pTrampoline[1]->SetPos(-3.0f, 0.5f, 20.0f);
	m_pTrampoline[1]->SetModelScale(0.2f, 0.3f, 0.2f);
	m_pTrampoline[2] = new Gimmick(Gimmick::TRAMPOLINE);
	m_pTrampoline[2]->SetPos(2.0f, 0.5f, 20.5f);
	m_pTrampoline[2]->SetModelScale(0.2f, 0.3f, 0.2f);

	// 消火栓生成
	m_pFireHydrant = new Gimmick(Gimmick::FIRE_HYDRANT);
	m_pFireHydrant->SetPos(5.0f, 1.0f, 10.0f);
	m_pFireHydrant->SetScale(1.0f, 2.0f, 1.0f);
	m_pFireHydrant->SetModelScale(1.0f, 1.0f, 1.0f);
	
	// 水の太さ・放物線の高さ
	m_pFireHydrant->SetWaterSize(1.0f, 4.0f);

	// 水の噴出距離
	m_pFireHydrant->SetWaterDistance(8.0f);

	// 水の噴出方向
	m_pFireHydrant->SetWaterAngle(0.0f);

	// プレイヤーの方向転換角度
	m_pFireHydrant->SetAngle(0.0f);

	//==================================================
	// UI用深度ステート
	//==================================================
	UIDepthInit();

	//==================================================
	//ゲームクリアUI
	//==================================================
	m_GameClearUI = new GameClearUI;

	//==================================================
	//ゲームオーバーUI
	//==================================================
	m_GameOverUI = new GameOverUI;

	//==================================================
	// 操作説明UIの生成
	//==================================================
	m_pControlGuide = new ControlGuide();

	// 表示位置
	m_pControlGuide->SetPos(650.0f,400.0f);

	// 表示サイズ
	m_pControlGuide->SetSize(500.0f, 300.0f);

	//==================================================
	// 風ギミック
	//==================================================
	m_pWindSystem = new Wind;
	m_pWindSystem->SetSpeed(5.0f);
	m_pWindSystem->SetDirection(Wind::RIGHT);
	m_pPlayer->SetWind(m_pWindSystem);

	//==================================================
	// 風UI
	//==================================================
	m_pWind = new WindUI;
	m_pWind->SetWind(m_pWindSystem);

	//==================================================
	//	サウンドの読み込みとBGM再生
	//==================================================

	SoundManager::GetInstance().LoadAcb("Main", "sounds/acb/SceneGameCueSheet.acb", "sounds/acb/SceneGameCueSheet.awb");
	SoundManager::GetInstance().SetCategoryVolume("BGM", 0.2f);
	SoundManager::GetInstance().SetCategoryVolume("SE", 0.2f);
	SoundManager::GetInstance().PlayBGM("Main", "GameBGM", 1000);

	//==================================================
	// ステージ編集用カメラ
	//==================================================
	m_pEditorCamera = new EditorCamera();

	// ステージエディター生成
	m_pStageEditor = new StageEditor();

	// ステージエディター初期化
	if (!m_pStageEditor->Init(
		m_pStageManager,
		m_pStageObject,
		max_object))
	{
		MessageBoxA(
			nullptr,
			"StageEditor initialization failed.",
			"StageEditor",
			MB_OK
		);

		delete m_pStageEditor;
		m_pStageEditor = nullptr;
	}

	// ステージエディターUI生成
	if (m_pStageEditor)
	{
		m_pStageEditorUI = new StageEditorUI();

		if (!m_pStageEditorUI->Init(m_pStageEditor))
		{
			MessageBoxA(
				nullptr,
				"StageEditorUI initialization failed.",
				"Error",
				MB_OK
			);

			delete m_pStageEditorUI;
			m_pStageEditorUI = nullptr;
		}
	}

}

// デストラクタ(実質)
void SceneManeger::Destructor()
{
	//==================================================
	// BGMの停止とサウンドの解放
	//==================================================
	SoundManager::GetInstance().StopBGM();
	SoundManager::GetInstance().UnloadAcb("Main");

	//==================================================
	// ゲームマネージャー
	//==================================================
	delete m_pGameManager;

	//==================================================
	// シーン
	//==================================================
	delete m_pSceneResult;

	//==================================================
	// カメラ
	//==================================================

	// 現在使用中のカメラは参照用なのでdeleteしない
	m_pCamera = nullptr;

	// プレイヤーが保持しているカメラへの参照も
	// プレイヤー削除時に使用される可能性があるため、
	// 先にプレイヤーを解放する

	//==================================================
	// プレイヤー
	//==================================================
	if (m_pPlayer)
	{
		delete m_pPlayer;
		m_pPlayer = nullptr;
	}

	//==================================================
	// 発射前のカメラ
	//==================================================
	if (m_pPlayerCamera)
	{
		delete m_pPlayerCamera;
		m_pPlayerCamera = nullptr;
	}

	//==================================================
	// 発射後のカメラ
	//==================================================
	if (m_pFollowCamera)
	{
		delete m_pFollowCamera;
		m_pFollowCamera = nullptr;
	}

	//==================================================
	// 地面
	//==================================================
	if (m_pGround)
	{
		delete m_pGround;
		m_pGround = nullptr;
	}


	//==================================================
	// パワーゲージ
	//==================================================
	if (m_pPowerGauge)
	{
		delete m_pPowerGauge;
		m_pPowerGauge = nullptr;
	}

	//==================================================
	// トップカメラ
	//==================================================
	if (m_tCamera)
	{
		delete m_tCamera;
		m_tCamera = nullptr;
	}

	//==================================================
	// 注視点
	//==================================================
	if (fPoint)
	{
		delete fPoint;
		fPoint = nullptr;
	}

	//==================================================
	// 壁
	//==================================================
	//if (m_pWall)
	//{
	//	delete m_pWall;
	//	m_pWall = nullptr;
	//}

	//==================================================
	// 敵
	//==================================================
	if (m_pEnemy)
	{
		delete m_pEnemy;
		m_pEnemy = nullptr;
	}


	//==================================================
	// オブジェクト
	//==================================================
	if (m_pStageObject)
	{
		for (int i = 0; i < max_object; i++)
		{
			if (m_pStageObject[i] == nullptr) continue;
			delete m_pStageObject[i];
			m_pStageObject[i] = nullptr;
		}
	}

	//==================================================
	// ステージマネージャー
	//==================================================

	delete m_pStageManager;
	m_pStageManager = nullptr;

	//破片
	if (m_pDebris)
	{
		delete m_pDebris;
		m_pDebris = nullptr;
	}

	//==================================================
	// UI用深度ステート
	//==================================================
	if (pUIDepthState)
	{
		pUIDepthState->Release();
		pUIDepthState = nullptr;
	}

	//==================================================
	// 操作説明UI
	//==================================================
	delete m_pControlGuide;
	m_pControlGuide = nullptr;

	//==================================================
	// アニメーションカメラ
	//==================================================
	if (m_aCamera)
	{
		delete m_aCamera;
		m_aCamera = nullptr;
	}

	//==================================================
	// ヒットストップ
	//==================================================
	if (m_pHitStop)
	{
		delete m_pHitStop;
		m_pHitStop = nullptr;
	}

	//==================================================
	// タイムメーター
	//==================================================
	delete m_timeMeter;
	m_timeMeter = nullptr;

	//==================================================
	// 状態初期化
	//==================================================
	m_isFollowCamera = false;

	//==================================================
	// ゲームクリアUI
	//==================================================
	if (m_GameClearUI)
	{
		delete m_GameClearUI;
		m_GameClearUI = nullptr;
	}
	//==================================================
	// ゲームオーバーUI
	//==================================================

	if (m_GameOverUI)
	{
		delete m_GameOverUI;
		m_GameOverUI = nullptr;
	}
	//==================================================
	// スカイボックス
	//==================================================
	if (m_pSkyBox)
	{
		delete m_pSkyBox;
		m_pSkyBox = nullptr;
	}
	//==================================================
	// 風UI
	//==================================================
	if (m_pWind)
	{
		delete m_pWind;
		m_pWind = nullptr;
	}

	//==================================================
	// 風ギミック
	//==================================================
	if (m_pWindSystem)
	{
		delete m_pWindSystem;
		m_pWindSystem = nullptr;
	}

	// ステージエディターUI解放
	if (m_pStageEditorUI)
	{
		delete m_pStageEditorUI;
		m_pStageEditorUI = nullptr;
	}

	//==================================================
	// ステージ編集用カメラの解放
	//==================================================
	if (m_pEditorCamera)
	{
		delete m_pEditorCamera;
		m_pEditorCamera = nullptr;
	}

	// ステージエディター解放
	if (m_pStageEditor)
	{
		delete m_pStageEditor;
		m_pStageEditor = nullptr;
	}
}

// 更新
void SceneManeger::UpdateManeger()
{
	//==================================================
	// ステージ編集モード
	//==================================================
	if (IsKeyTrigger(VK_F1) && m_pEditorCamera)
	{
		m_isEditMode = !m_isEditMode;

		if (m_isEditMode)
		{
			m_pEditorCamera->Reset();

			// 編集モード開始時だけGUIのマウス入力を同期
			if (m_pStageEditorUI)
			{
				m_pStageEditorUI->SyncInput();
			}

			m_oldEditorMouse =
				(GetAsyncKeyState(VK_LBUTTON)
					& 0x8000) != 0;

			m_editorHasHit = false;
            if (m_pStageEditor)
                m_pStageEditor->UpdatePreview(false, m_editorHitPos);
		}

		// 編集終了後の経過時間の急増を防止
		m_currentTime =
			static_cast<float>(timeGetTime());

		m_prevTime = m_currentTime;

		return;
	}

	// 編集中はゲームを更新しない
	if (m_isEditMode)
	{
		UpdateEditor();
		return;
	}


	if (m_pPlayer->GetState() != 4)
	{
		if (IsKeyTrigger(VK_ESCAPE))
		{
			RestartGame();
		}

		if (GamePad::GetInstance().IsTrigger(GamePad::Button_Start))
		{
			RestartGame();
		}

	}

	
	m_prevTime = m_currentTime;
	m_currentTime = timeGetTime();
	m_deltaTime = (m_currentTime - m_prevTime) / 1000;
	m_pHitStop->Update(m_deltaTime);

	if (DrawContoller == false && IsKeyTrigger(VK_TAB))
	{
		DrawContoller = true;
	}
	else if (DrawContoller == true && IsKeyTrigger(VK_TAB))
	{
		DrawContoller = false;
	}
	if (DrawContoller == false && GamePad::GetInstance().IsTrigger(GamePad::Button_Back))
	{
		DrawContoller = true;
	}
	else if (DrawContoller == true && GamePad::GetInstance().IsTrigger(GamePad::Button_Back))
	{
		DrawContoller = false;
	}

	// 破片の演出中
	if (m_waitDebris)
	{
		// 全ての破片が消えたか確認
		if (m_pDebris->UpdateDebris())
		{
			m_waitDebris = false;
			// Replay中はカメラの操作を許可
			if (m_replay)
			{
				m_pCamera = m_pFollowCamera;
				m_pCamera->Update();
			}
			// リザルトシーンへ移行
			if (!m_replay)
			{
				ChangeScene(SceneType::SCENE_RESULT);
			}
			else
			{
				ChangeScene(SceneType::SCENE_REPLAY);
			}
		}

		return;
	}

		if (m_AnimeStep == true)
		{ 
			
			switch (m_cameraPattern)
			{
			case 1:
				// Pattern1：プレイヤーの周囲を回転
				m_aCamera->PatternUpdate4();

				if (m_aCamera->Anime == false)
				{
					m_aCamera->StartAnime();
					m_cameraPattern = 2;
				}
				break;

			case 2:
				// Pattern2：敵からプレイヤーへ移動
				m_aCamera->PatternUpdate3();

				if (m_aCamera->Anime == false)
				{
					m_aCamera->StartAnime();
					m_cameraPattern = 3;

				}
				break;
			case 3:
				m_aCamera->PatternUpdate1();
				if (m_aCamera->Anime == false)
				{
					m_aCamera->StartAnime();
					m_AnimeStep = false;
					m_nScene = ShotMode;
					m_pCamera = m_pPlayerCamera;
					if (m_timeMeter) m_timeMeter->Start();
				}
				break;

			}
		}
		if (m_AnimeStep == false)
		{
			switch (m_sceneType)
			{
			case SceneType::SCENE_TITLE:
				// タイトルの更新
				return;

			case SceneType::SCENE_RESULT:
				// リザルトの更新
				m_pSceneResult->Update();
				
				if (GameClear == true && IsKeyTrigger(VK_DOWN))
				{
					if (SelectNumber < 4)
					{
						SelectNumber += 1;
					}
				}
				if (GameClear == true && GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Down))
				{
					if (SelectNumber < 4)
					{
						SelectNumber += 1;
					}
				}

				if (GameClear == true && IsKeyTrigger(VK_UP))
				{
					if (SelectNumber > 1)
					{
						SelectNumber -= 1;
					}
				}
				if (GameClear == true && GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Up))
				{
					if (SelectNumber > 1)
					{
						SelectNumber -= 1;
					}
				}

				if (GameClear == true && SelectNumber == 3 && IsKeyTrigger(VK_RETURN))
				{
					
						m_pGameManager->Reset();
						ChangeScene(SceneType::SCENE_REPLAY);

						m_pEnemy->Reset();

						// 追加
						m_waitDebris = false;
						m_debrisCreated = false;
						m_pPlayer->Replay(0.0f, 4.3f, -6.0f);
						m_pEnemy->Reset();

						m_replay = true;
					
				}
				if (GameClear == true && SelectNumber == 3 && GamePad::GetInstance().IsTrigger(GamePad::Button_A))
				{

					m_pGameManager->Reset();
					ChangeScene(SceneType::SCENE_REPLAY);

					m_pEnemy->Reset();

					// 追加
					m_waitDebris = false;
					m_debrisCreated = false;
					m_pPlayer->Replay(0.0f, 4.3f, -6.0f);
					m_pEnemy->Reset();

					m_replay = true;

				}


				
				if (GameClear == true && SelectNumber == 2 && IsKeyTrigger(VK_RETURN))
				{
					RestartGame();
				
				}
				if (GameClear == true && SelectNumber == 2 && GamePad::GetInstance().IsTrigger(GamePad::Button_A))
				{
					RestartGame();

				}
				if (GameClear == false && IsKeyTrigger(VK_DOWN))
				{
					if (SelectNumber < 3)
					{
						SelectNumber += 1;
					}
				}
				if (GameClear == false && GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Down))
				{
					if (SelectNumber < 3)
					{
						SelectNumber += 1;
					}
				}

				if (GameClear == false && IsKeyTrigger(VK_UP))
				{
					if (SelectNumber > 1)
					{
						SelectNumber -= 1;
					}
				}
				if (GameClear == false && GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Up))
				{
					if (SelectNumber > 1)
					{
						SelectNumber -= 1;
					}
				}

				if (GameClear == false && SelectNumber == 2 && IsKeyTrigger(VK_RETURN))
				{

					m_pGameManager->Reset();
					ChangeScene(SceneType::SCENE_REPLAY);

					m_pEnemy->Reset();

					m_waitDebris = false;
					m_debrisCreated = false;
					m_pPlayer->Replay(0.0f, 4.3f, -6.0f);
					m_replay = true;
					
				}
				if (GameClear == false && SelectNumber == 2 && GamePad::GetInstance().IsTrigger(GamePad::Button_A))
				{

					m_pGameManager->Reset();
					ChangeScene(SceneType::SCENE_REPLAY);

					m_pEnemy->Reset();

					m_waitDebris = false;
					m_debrisCreated = false;
					m_pPlayer->Replay(0.0f, 4.3f, -6.0f);
					m_replay = true;

				}

				if (GameClear == false && SelectNumber == 1 && IsKeyTrigger(VK_RETURN))
				{
					RestartGame();
				
				}
				if (GameClear == false && SelectNumber == 1 && GamePad::GetInstance().IsTrigger(GamePad::Button_A))
				{
					RestartGame();

				}
				
				return;

			case SceneType::SCENE_GAME:
				// 既存のゲーム更新処理へ進む
				break;
			case SceneType::SCENE_REPLAY:

				

				if (IsKeyTrigger('R'))
				{
					m_pGameManager->Reset();
					m_pEnemy->Reset();

					// 破片の生成状態をリセット
					m_waitDebris = false;
					m_debrisCreated = false;
					m_pPlayer->Replay(0.0f, 4.3f, -6.0f);
					m_pEnemy->Reset();

				}
				if (IsKeyTrigger('T'))
				{
					ChangeScene(SceneType::SCENE_RESULT);
					m_replay = false;

				}
				if (IsKeyTrigger(VK_UP))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);
				if(IsKeyTrigger(VK_DOWN))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_PLAY);
				if(IsKeyTrigger(VK_LEFT))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_REWIND);
				if(IsKeyTrigger(VK_RIGHT))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_FASTFORWARD);

				if (GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Up))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);
				if (GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Down))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_PLAY);
				if (GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Left))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_REWIND);
				if (GamePad::GetInstance().IsDPadTrigger(GamePad::DPad_Right))	m_pPlayer->SetReplayState(Replaymovie::REPLAY_FASTFORWARD);


				if (m_pPlayer->GetReplayState() == Replaymovie::REPLAY_REWIND ||
					m_pPlayer->GetReplayState() == Replaymovie::REPLAY_FASTFORWARD)
				{
					// キーボード・ゲームパッドの入力を取得
					bool leftPressed =
						IsKeyPress(VK_LEFT) ||
						GamePad::GetInstance().IsDPadPressed(GamePad::DPad_Left);

					bool rightPressed =
						IsKeyPress(VK_RIGHT) ||
						GamePad::GetInstance().IsDPadPressed(GamePad::DPad_Right);

					// 巻き戻し中に左入力を離した場合
					if (m_pPlayer->GetReplayState() == Replaymovie::REPLAY_REWIND &&
						!leftPressed)
					{
						m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);
					}

					// 早送り中に右入力を離した場合
					if (m_pPlayer->GetReplayState() == Replaymovie::REPLAY_FASTFORWARD &&
						!rightPressed)
					{
						m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);
					}
				}

				break;
			}

			//射撃モードとカメラモードの切り替え
			if (IsKeyTrigger('M') || GamePad::GetInstance().IsTrigger(GamePad::Button_X))
			{
				if (m_nScene == ShotMode)
				{
					// 角度調整中のみTopCameraに移行可能
					if (m_pPlayer->IsAngleAdjusting())
					{
						m_nScene = F_CameraMode;

						// 予測軌道の始点に戻す
						m_tCamera->RestPathPosition();
					}
				}
				else if (m_nScene == F_CameraMode)
				{
					// 射撃モードに戻る
					m_nScene = ShotMode;
				}
			}
			//シーン切り替え
			switch (m_nScene)
			{

				//正面のトップカメラ
			case F_CameraMode:
				
				m_pPlayer->Update();

				
				if (!m_pPlayer->IsAngleAdjusting())
				{
					// 通常の射撃モードに戻す
					m_nScene = ShotMode;

					// 通常カメラに切り替える
					m_isFollowCamera = false;
					m_pCamera = m_pPlayerCamera;

					// 切り替えたフレームでカメラを更新
					m_pCamera->Update();
				}
				else
				{
					// 角度調整中はトップカメラを更新
					m_tCamera->Update();
				}

				m_pWind->Update();

				break;

			case ShotMode:
				m_pGround->Update();
				m_pWind->Update();
				// プレイヤーが移動する前に座標を保存
				DirectX::XMFLOAT3 oldPos =
					m_pPlayer->GetPos();

				if (!m_pHitStop->IsHitStopActive())
				{
					// 更新前の接地状態
					bool wasHit = m_pPlayer->GetHit();

					// 更新前に下降していたか
					bool wasFalling =
						m_pPlayer->IsFlying() &&
						m_pPlayer->GetVelocity().y < 0.0f;

					// プレイヤーを更新
					m_pPlayer->Update();

					// 空中から地面に着地した瞬間だけ判定
					bool justLanded =
						!wasHit &&
						wasFalling &&
						m_pPlayer->GetHit() &&
						m_pPlayer->GetPos().y <= 1.001f;

					if (justLanded)
					{
						// 着地時の短いヒットストップ
						m_pHitStop->StartHitStop(0.05f);
					}
				}

				// 発射後は追従カメラに切り替える
				if (m_pPlayer->IsFlying())
				{
					m_isFollowCamera = true;
				}

				// 発射前の状態に戻ったら通常カメラに戻す
				if (m_pPlayer->IsAiming())
				{
					m_isFollowCamera = false;
				}

				// 使用するカメラを選択
				if (m_isFollowCamera)
				{
					m_pCamera = m_pFollowCamera;
				}
				else
				{
					m_pCamera = m_pPlayerCamera;
				}

				for (int i = 0;i < 3;i++)
				{
					// トランポリン更新
					if (m_pTrampoline[i])
					{
						m_pTrampoline[i]->Update(
							m_pPlayer, oldPos
						);
					}

				}
			
				// 消火栓更新
				/*if (m_pFireHydrant)
				{
					m_pFireHydrant->Update(
						m_pPlayer, oldPos
					);
				}*/

			
					// 選択したカメラを更新
					m_pCamera->Update();
				

				// 壁が生成されている場合のみ更新
				if (m_pWall)
				{
					m_pWall->Update();
				}
				break;

			}

			

			if (m_pPowerGauge)
			{
				m_pPowerGauge->Update();
			}

			//それぞれの当たり判定を取得
			Collision::Box playerCollision = m_pPlayer->GetCollisionBox();
			//Collision::Box wallCollision = m_pWall->GetCollisionBox();

			//当たり判定をもとに衝突判定を実施
			//Collision::Result result = Collision::Hit(playerCollision, wallCollision);
			Collision::Result result;
			Collision::Box groundCollision;

			for (int i = 0;i < max_object;i++)
			{
				if (m_pStageObject[i] == nullptr) continue;
				groundCollision = m_pStageObject[i]->GetCollisionBox();
				//当たり判定をもとに衝突判定を実施
				result = Collision::Hit(playerCollision, groundCollision);

				if (result.isHit) {
					m_pPlayer->Hit();
				}

			}


			//if (m_timeMeter)
			//{
			//	// 仮：60FPS固定
			//	m_timeMeter->Update(1.0f / 60.0f);
			//}

			bool pHit = m_pPlayer->GetHit();
			bool eAlive = m_pEnemy->GetHit();

			//＝＝＝ゲームクリア判定＝＝＝
			if (pHit == true && eAlive == false)
			{
				m_pGameManager->GameClear();
				GameClear = true;
			}

			//＝＝＝ゲームオーバー判定＝＝＝
			if (pHit == true && eAlive == true && !m_waitDebris && !m_debrisCreated)
			{
				m_pDebris->DebrisCreate(m_pPlayer->GetHitPos());
				m_pGameManager->GameOver();
				GameClear = false;

				// 破片の演出終了待ちを開始
				m_waitDebris = true;

				// 破片生成済み
				m_debrisCreated = true;
			}
			


			// ゲームクリア・ゲームオーバー判定
			GameState state = m_pGameManager->GetGameState();

			if (!m_replay && (state == GameState::CLEAR ||
				(state == GameState::OVER && !m_waitDebris)))
			{
					ChangeScene(SceneType::SCENE_RESULT);
				return;
			}
		}
	
	
	
	// オブジェクト
	if (m_pStageObject)
	{
		for (int i = 0; i < max_object; i++)
		{
			if (m_pStageObject[i] == nullptr) continue;
			m_pStageObject[i]->Update();
		}
	}
	
	// 敵の更新
	if (m_pEnemy)
	{
		// 倒された後も更新する
		m_pEnemy->Update();

		// 倒される前だけ当たり判定を行う
		if (m_pEnemy->IsAlive() &&
			m_pPlayer->IsFlying())
		{
			Collision::Box playerCollision =
				m_pPlayer->GetCollisionBox();

			Collision::Box enemyCollision =
				m_pEnemy->GetCollisionBox();

			Collision::Result result =
				Collision::Hit(
					playerCollision,
					enemyCollision
				);

			if (result.isHit)
			{
				// ヒットストップ
				m_pHitStop->StartHitStop(0.35f);

				// プレイヤーの進行方向に敵を吹き飛ばす
				m_pEnemy->Hit(
					m_pPlayer->GetVelocity()
				);
			}
			
		}
	}
}

void SceneManeger::DrawManeger()
{
	// 編集モードの描画
	if (m_isEditMode)
	{
		DrawEditor();
		return;
	}
	else
	{
		// 移動途中ならキャンセル
		if (m_pStageEditor)
		{
			m_pStageEditor->CancelMove();
		}

		DXGI_SWAP_CHAIN_DESC desc{};

		if (GetSwapChain() &&
			SUCCEEDED(GetSwapChain()->GetDesc(&desc)))
		{
			SetWindowTextA(
				desc.OutputWindow,
				"DX22_Golf"
			);
		}
	}

	bool m_pHit = m_pPlayer->GetHit();
	SetDepthTest(DEPTH_ENABLE);
	Camera* SkyCamera = nullptr;

	if (m_AnimeStep)
	{
		SkyCamera = m_aCamera;
	}
	else if (m_nScene == F_CameraMode)
	{
		SkyCamera = m_tCamera;
	}
	else
	{
		SkyCamera = m_pCamera;
	}
	//カメラ行列を設定
	if (SkyCamera)
	{
		DirectX::XMFLOAT4X4 view =
			SkyCamera->GetViewMatrix(true);

		DirectX::XMFLOAT4X4 projection =
			SkyCamera->GetProjectionMatrix(true);

		Geometory::SetView(view);
		Geometory::SetProjection(projection);

		ShaderList::SetView(view);
		ShaderList::SetProjection(projection);
	}
	//その後にスカイスフィアを描画
	if (m_pSkyBox && SkyCamera)
	{
		DirectX::XMFLOAT3 pos = SkyCamera->GetPos();
		//========================================
		// カメラごとの背景画像位置
		//========================================
		float offsetY = 0.0f;

		if (SkyCamera == m_aCamera)
		{
			// アニメーションカメラ
			offsetY = 0.00f;
		}
		else if (SkyCamera == m_tCamera)
		{
			// TopCamera
			offsetY = 0.00f;
		}
		else if (SkyCamera == m_pFollowCamera)
		{
			// 追従カメラ
			offsetY = 0.00f;
		}
		else if (SkyCamera == m_pPlayerCamera)
		{
			// 通常カメラ
			offsetY = 0.00f;
		}
		m_pSkyBox->SetOffsetY(offsetY);

		m_pSkyBox->SetPos(pos.x, pos.y, pos.z);

		ID3D11RasterizerState* oldState = nullptr;
		GetContext()->RSGetState(&oldState);

		SetCullingMode(D3D11_CULL_NONE);

		SetDepthTest(DEPTH_DISABLE);
		m_pSkyBox->Draw();
		SetDepthTest(DEPTH_ENABLE);

		GetContext()->RSSetState(oldState);

		if (oldState)
		{
			oldState->Release();
		}
	}

	//注視点を描画
	if (!m_AnimeStep && m_nScene == F_CameraMode)
	{
		fPoint->Draw();
	}
	if (m_AnimeStep == true)
	{
		Geometory::SetView(m_aCamera->GetViewMatrix(true));
		Geometory::SetProjection(m_aCamera->GetProjectionMatrix(true));
		ShaderList::SetView(m_aCamera->GetViewMatrix(true));
		ShaderList::SetProjection(m_aCamera->GetProjectionMatrix(true));
	}


// デバッグ用ライン
#ifdef _DEBUG
		Geometory::DrawLines();
#endif
	//常に表示するもの
	m_pGround->Draw();
	m_pPlayer->Draw();
	m_pDebris->DrawDebris();

	for (int i = 0;i < 3;i++)
	{
		m_pTrampoline[i]->Draw();
	}
	//m_pFireHydrant->Draw();

	// オブジェクト
	if (m_pStageObject)
	{
		for (int i = 0; i < max_object; i++)
		{
			if (m_pStageObject[i] == nullptr) continue;
			m_pStageObject[i]->Draw();
		}
	}

	//当たったら消えるもの
	if (m_pEnemy)
	{
		m_pEnemy->Draw();
	}

	if (!m_replay &&
		m_sceneType == SceneType::SCENE_RESULT)
	{
		if (GameClear == true)
		{
			if (SelectNumber == 1)
			{
				m_GameClearUI->Draw();
			}
			else if (SelectNumber == 2)
			{
				m_GameClearUI->Draw_2();
			}
			else if (SelectNumber == 3)
			{
				m_GameClearUI->Draw_3();
			}
			else if (SelectNumber == 4)
			{
				m_GameClearUI->Draw_4();
			}
		}
		if (GameClear == false && !m_waitDebris)
		{
			if (SelectNumber == 1)
			{
				m_GameOverUI->Draw();
			}
			else if (SelectNumber == 2)
			{
				m_GameOverUI->Draw_2();
			}
			else if (SelectNumber == 3)
			{
				m_GameOverUI->Draw_3();
			}
		}
	}
	if (DrawContoller == true)
	{
		// 操作説明UIの描画
		if (m_pControlGuide)
		{
			m_pControlGuide->Draw();
		}
	}
	// 3D描画後にUIを表示
	if ((!m_AnimeStep && m_sceneType == SceneType::SCENE_GAME) || m_sceneType == SceneType::SCENE_REPLAY)
	{
		UIDraw();
		
	}
}

// シーン遷移
void SceneManeger::ChangeScene(SceneType nextScene)
{
	m_sceneType = nextScene;
}

int SceneManeger::GetScene()
{
	return m_nScene;
}

bool SceneManeger::GetAnime()
{
	return m_AnimeStep;
}


// UI用深度テスト初期化
void SceneManeger::UIDepthInit()
{
	// UI用深度ステートの設定
	D3D11_DEPTH_STENCIL_DESC desc = {};

	desc.DepthEnable = FALSE;
	desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	desc.DepthFunc = D3D11_COMPARISON_ALWAYS;

	// 深度ステート生成
	HRESULT hr = GetDevice()->CreateDepthStencilState(
		&desc,
		&pUIDepthState
	);

	if (FAILED(hr))
	{
		MessageBox(
			NULL,
			"UI用深度ステートの生成に失敗しました",
			"エラー",
			MB_OK | MB_ICONERROR
		);
	}
}

void SceneManeger::UIDraw()
{
	// 深度テスト変更
	ID3D11DeviceContext* context = GetContext();

	// 元の深度設定を保存
	ID3D11DepthStencilState* oldState = nullptr;
	UINT oldStencilRef = 0;

	context->OMGetDepthStencilState(
		&oldState,
		&oldStencilRef
	);

	// UI用の深度設定
	context->OMSetDepthStencilState(
		pUIDepthState,
		0
	);
	// 風UIの描画
	if (m_pWind)
	{
		m_pWind->Draw();
	}
	//--------------------------------------------------
	// 描画
	//--------------------------------------------------
	// パワーゲージの描画
	if (m_nScene == ShotMode && m_pPowerGauge)
	{
		m_pPowerGauge->Draw();
	}

	// タイムメーターの描画
	if (m_timeMeter)
	{
		//m_timeMeter->Draw();
	}
	//--------------------------------------------------

	

	// 元の設定に戻す
	context->OMSetDepthStencilState(
		oldState,
		oldStencilRef
	);

	if (oldState)
		oldState->Release();
}

// リスタート
void SceneManeger::RestartGame()
{
	// 破片生成状態のリセット
	m_waitDebris = false;
	m_debrisCreated = false;

	SelectNumber = 1;
	//クリア状態リセット
	GameClear = false;
	// ゲームの進行状態をリセット
	m_pGameManager->Reset();

	//カメラリセット
	m_isFollowCamera = false;
	m_pCamera = m_pPlayerCamera;

	// プレイヤーの状態をリセット
	m_pPlayer->initialize();
	// 敵の状態をリセット
	m_pEnemy->Reset();

	//リプレイを強制終了
	m_replay = false;


	// タイムメーターのリセット
	if (m_timeMeter)
	{
		m_timeMeter->Reset();
		m_timeMeter->Start();
	}
	// 射撃モードへ戻す
	m_nScene = ShotMode;
	// ゲームシーンへ切り替え
	ChangeScene(SceneType::SCENE_GAME);
}

// ステージエディター更新
void SceneManeger::UpdateEditor()
{
	if (!m_pEditorCamera || !m_pGround)
		return;

	// GUI更新
	bool mouseOnUI = false;
	bool keyboardCaptured = false;

	if (m_pStageEditorUI)
	{
		// マウス入力更新は1フレームに1回だけ行う
		m_pStageEditorUI->Update();

		mouseOnUI =
			m_pStageEditorUI->IsMouseOnUI();
		keyboardCaptured = m_pStageEditorUI->IsKeyboardCaptured();
	}

	// GUI上ではカメラ操作を停止
	if (!IsKeyPress(VK_CONTROL) && !mouseOnUI && !keyboardCaptured)
	{
		m_pEditorCamera->Update();
	}

	// マウスレイ
	DirectX::XMFLOAT3 origin{};
	DirectX::XMFLOAT3 direction{};

	m_editorHasHit = false;

	bool hasRay = false;

	// GUI上・数値入力中はレイを生成しない
	if (!mouseOnUI && !keyboardCaptured)
	{
		hasRay =
			m_pEditorCamera->GetMouseRay(
				origin,
				direction
			);

		if (hasRay)
		{
			m_editorHasHit =
				m_pGround->Raycast(
					origin,
					direction,
					m_editorHitPos
				);
		}
	}

	// 左クリック取得
	bool mousePressed =
		(GetAsyncKeyState(VK_LBUTTON)
			& 0x8000) != 0;

	bool mouseTrigger =
		mousePressed && !m_oldEditorMouse;

	m_oldEditorMouse = mousePressed;

	// 数値入力中は通常の編集ショートカットを停止
	if (m_pStageEditor && !keyboardCaptured)
	{
		m_pStageEditor->Update(
			mouseTrigger &&
			hasRay &&
			!mouseOnUI,

			m_editorHasHit,
			m_editorHitPos,
			origin,
			direction
		);
	}

    // GUI上・入力中・地面に当たらない場合は非表示
    if (m_pStageEditor)
        m_pStageEditor->UpdatePreview(
            m_editorHasHit && !mouseOnUI && !keyboardCaptured,
            m_editorHitPos);
}

// ステージエディター描画
void SceneManeger::DrawEditor()
{
	if (!m_pEditorCamera)
		return;

	SetDepthTest(DEPTH_ENABLE);

	// カメラ行列取得
	DirectX::XMFLOAT4X4 view =
		m_pEditorCamera->GetViewMatrix(true);

	DirectX::XMFLOAT4X4 projection =
		m_pEditorCamera->GetProjectionMatrix(true);

	// カメラ行列設定
	Geometory::SetView(view);
	Geometory::SetProjection(projection);

	ShaderList::SetView(view);
	ShaderList::SetProjection(projection);

	// 地面
	if (m_pGround)
		m_pGround->Draw();

	// ステージオブジェクト
	for (int i = 0; i < max_object; ++i)
	{
		if (m_pStageObject[i])
			m_pStageObject[i]->Draw();
	}

	// プレイヤー
	if (m_pPlayer)
		m_pPlayer->Draw();

	// 敵
	if (m_pEnemy)
		m_pEnemy->Draw();

	// トランポリン
	for (int i = 0; i < 3; ++i)
	{
		if (m_pTrampoline[i])
			m_pTrampoline[i]->Draw();
	}

    // 不透明なモデルの描画後、GUIより前にプレビューを描画
    if (m_pStageEditor && m_editorHasHit)
    {
        ShaderList::SetView(view);
        ShaderList::SetProjection(projection);
        m_pStageEditor->DrawPreview();
    }

	//==================================================
	// 選択中のオブジェクトを表示
	//==================================================
	if (m_pStageEditor)
	{
		SetDepthTest(DEPTH_DISABLE);

		Geometory::SetView(view);
		Geometory::SetProjection(projection);

		m_pStageEditor->Draw();

		Geometory::DrawLines();

		SetDepthTest(DEPTH_ENABLE);
	}

	//==================================================
	// マウスと地面の交点を表示
	//==================================================
	// 既存のデバッグラインを先に描画
	Geometory::DrawLines();

	if (m_editorHasHit &&(!m_pStageEditor || m_pStageEditor->GetMode() == EditorMode::PLACE || m_pStageEditor->IsMoving()))
	{
		// 深度テストを無効化
		SetDepthTest(DEPTH_DISABLE);

		DirectX::XMFLOAT3 pos = m_editorHitPos;

		// 高さ補正をマーカーにも反映
		if (m_pStageEditor)
		{
			pos.y +=
				m_pStageEditor->GetHeightOffset();
		}

		// マーカーを地面から少し浮かせる
		pos.y += 0.2f;

		// マーカーの大きさ
		float size = 1.0f;
		float height = 3.0f;

		// 黄色
		DirectX::XMFLOAT4 color(
			1.0f, 1.0f, 0.0f, 1.0f);

		// X軸方向
		Geometory::AddLine(
			{ pos.x - size, pos.y, pos.z },
			{ pos.x + size, pos.y, pos.z },
			color
		);

		// Z軸方向
		Geometory::AddLine(
			{ pos.x, pos.y, pos.z - size },
			{ pos.x, pos.y, pos.z + size },
			color
		);

		// 上方向に長い線を表示
		Geometory::AddLine(
			pos,
			{ pos.x, pos.y + height, pos.z },
			color
		);

		// 上部の十字マーカー
		Geometory::AddLine(
			{ pos.x - size, pos.y + height, pos.z },
			{ pos.x + size, pos.y + height, pos.z },
			color
		);

		Geometory::AddLine(
			{ pos.x, pos.y + height, pos.z - size },
			{ pos.x, pos.y + height, pos.z + size },
			color
		);

		// カメラ行列を再設定
		Geometory::SetView(view);
		Geometory::SetProjection(projection);

		// マーカー描画
		Geometory::DrawLines();

		// 深度テストを元に戻す
		SetDepthTest(DEPTH_ENABLE);
	}

	//==================================================
	// ステージエディターUI描画
	//==================================================
	if (m_pStageEditorUI)
	{
		m_pStageEditorUI->Draw();
	}
}