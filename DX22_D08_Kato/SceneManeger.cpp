//＝＝＝インクルード＝＝＝
#include "SceneManeger.h"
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
	// オブジェクト
	//==================================================
	//家
	m_pStageObject[0] = new RedHouse();
	m_pStageObject[0]->SetPos(-5.0f, 0.0f, -6.0f);
	m_pStageObject[0]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[1] = new RedHouse();
	m_pStageObject[1]->SetPos(0.0f, 0.0f, -6.0f);
	m_pStageObject[1]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[2] = new RedHouse();
	m_pStageObject[2]->SetPos(5.0f, 0.0f, -6.0f);
	m_pStageObject[2]->SetScale(1.0f, 1.0f, 1.0f);

	//木柵
	m_pStageObject[3] = new WoodFence();
	m_pStageObject[3]->SetPos(-8.0f, 0.0f, -1.0f);
	m_pStageObject[3]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[4] = new WoodFence();
	m_pStageObject[4]->SetPos(-4.0f, 0.0f, -1.0f);
	m_pStageObject[4]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[5] = new WoodFence();
	m_pStageObject[5]->SetPos(0.0f, 0.0f, -1.0f);
	m_pStageObject[5]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[6] = new WoodFence();
	m_pStageObject[6]->SetPos(4.0f, 0.0f, -1.0f);
	m_pStageObject[6]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[7] = new WoodFence();
	m_pStageObject[7]->SetPos(8.0f, 0.0f, -1.0f);
	m_pStageObject[7]->SetScale(1.0f, 1.0f, 1.0f);

	//草
	m_pStageObject[8] = new Bush();
	m_pStageObject[8]->SetPos(-4.0f, 0.0f, -4.5f);
	m_pStageObject[8]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[9] = new Bush();
	m_pStageObject[9]->SetPos(1.0f, 0.0f, -4.5f);
	m_pStageObject[9]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[10] = new Bush();
	m_pStageObject[10]->SetPos(6.0f, 0.0f, -4.5f);
	m_pStageObject[10]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[11] = new Bush();
	m_pStageObject[11]->SetPos(-8.0f, 0.0f, 0.0f);
	m_pStageObject[11]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[12] = new Bush();
	m_pStageObject[12]->SetPos(-5.5f, 0.0f, 0.0f);
	m_pStageObject[12]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[13] = new Bush();
	m_pStageObject[13]->SetPos(-3.0f, 0.0f, 0.0f);
	m_pStageObject[13]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[14] = new Bush();
	m_pStageObject[14]->SetPos(-0.5f, 0.0f, 0.0f);
	m_pStageObject[14]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[15] = new Bush();
	m_pStageObject[15]->SetPos(2.0f, 0.0f, 0.0f);
	m_pStageObject[15]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[16] = new Bush();
	m_pStageObject[16]->SetPos(4.5f, 0.0f, 0.0f);
	m_pStageObject[16]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[17] = new Bush();
	m_pStageObject[17]->SetPos(7.0f, 0.0f, 0.0f);
	m_pStageObject[17]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[18] = new Bush();
	m_pStageObject[18]->SetPos(9.0f, 0.0f, 1.0f);
	m_pStageObject[18]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[18]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[19] = new Bush();
	m_pStageObject[19]->SetPos(9.0f, 0.0f, 6.0f);
	m_pStageObject[19]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[19]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[20] = new Bush();
	m_pStageObject[20]->SetPos(9.0f, 0.0f, 8.5f);
	m_pStageObject[20]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[20]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[21] = new Bush();
	m_pStageObject[21]->SetPos(9.0f, 0.0f, 11.0f);
	m_pStageObject[21]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[21]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[22] = new Bush();
	m_pStageObject[22]->SetPos(-9.0f, 0.0f, 2.0f);
	m_pStageObject[22]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[22]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[23] = new Bush();
	m_pStageObject[23]->SetPos(-9.0f, 0.0f, 4.5f);
	m_pStageObject[23]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[23]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[24] = new Bush();
	m_pStageObject[24]->SetPos(-9.0f, 0.0f, 7.0f);
	m_pStageObject[24]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[24]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[25] = new Bush();
	m_pStageObject[25]->SetPos(-9.0f, 0.0f, 12.0f);
	m_pStageObject[25]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[25]->SetRotate(1.0f, 90.0f, 1.0f);
	m_pStageObject[26] = new Bush();
	m_pStageObject[26]->SetPos(-7.0f, 0.0f, 13.0f);
	m_pStageObject[26]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[27] = new Bush();
	m_pStageObject[27]->SetPos(-4.5f, 0.0f, 13.0f);
	m_pStageObject[27]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[28] = new Bush();
	m_pStageObject[28]->SetPos(-2.0f, 0.0f, 13.0f);
	m_pStageObject[28]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[29] = new Bush();
	m_pStageObject[29]->SetPos(0.5f, 0.0f, 13.0f);
	m_pStageObject[29]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[30] = new Bush();
	m_pStageObject[30]->SetPos(3.0f, 0.0f, 13.0f);
	m_pStageObject[30]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[31] = new Bush();
	m_pStageObject[31]->SetPos(5.5f, 0.0f, 13.0f);
	m_pStageObject[31]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[32] = new Bush();
	m_pStageObject[32]->SetPos(8.0f, 0.0f, 13.0f);
	m_pStageObject[32]->SetScale(1.0f, 1.0f, 1.0f);

	//ポール
	m_pStageObject[33] = new Paul();
	m_pStageObject[33]->SetPos(-9.0f, 0.0f, 10.0f);
	m_pStageObject[33]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[34] = new Paul();
	m_pStageObject[34]->SetPos(-9.0f, 0.0f, 9.0f);
	m_pStageObject[34]->SetScale(1.0f, 1.0f, 1.0f);

	//Uポール
	m_pStageObject[35] = new UPaul();
	m_pStageObject[35]->SetPos(9.0f, 0.0f, 3.0f);
	m_pStageObject[35]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[35]->SetRotate(0.0f, 90.0f, 0.0f);
	m_pStageObject[36] = new UPaul();
	m_pStageObject[36]->SetPos(9.0f, 0.0f, 4.0f);
	m_pStageObject[36]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[36]->SetRotate(0.0f, 90.0f, 0.0f);

	//シーソー
	m_pStageObject[37] = new Siso();
	m_pStageObject[37]->SetPos(-4.0f, 0.0f, 7.0f);
	m_pStageObject[37]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[37]->SetRotate(0.0f, 90.0f, 0.0f);

	//滑り台
	m_pStageObject[38] = new Suberidai();
	m_pStageObject[38]->SetPos(4.0f, 0.0f, 6.0f);
	m_pStageObject[38]->SetScale(1.0f, 1.0f, 1.0f);

	//木
	m_pStageObject[39] = new Wood();
	m_pStageObject[39]->SetPos(-7.0f, 0.0f, 11.0f);
	m_pStageObject[39]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[40] = new Wood();
	m_pStageObject[40]->SetPos(8.0f, 0.0f, 11.0f);
	m_pStageObject[40]->SetScale(1.0f, 1.0f, 1.0f);

	//車
	m_pStageObject[41] = new BlueCar();
	m_pStageObject[41]->SetPos(5.0f, 0.0f, 19.5f);
	m_pStageObject[41]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[41]->SetRotate(0.0f, 270.0f, 0.0f);
	m_pStageObject[42] = new RedCar();
	m_pStageObject[42]->SetPos(5.0f, 0.0f, 22.5f);
	m_pStageObject[42]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[42]->SetRotate(0.0f, 270.0f, 0.0f);
	m_pStageObject[43] = new BrokenBlueCar();
	m_pStageObject[43]->SetPos(-5.0f, 0.0f, 22.5f);
	m_pStageObject[43]->SetScale(1.0f, 1.0f, 1.0f);
	m_pStageObject[43]->SetRotate(0.0f, 90.0f, 0.0f);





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
}

// 更新
void SceneManeger::UpdateManeger()
{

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


				if (m_pPlayer->GetReplayState() == Replaymovie::REPLAY_REWIND || m_pPlayer->GetReplayState() == Replaymovie::REPLAY_FASTFORWARD)
				{
					if (!(IsKeyPress(VK_LEFT) || IsKeyPress(VK_RIGHT)))
						m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);

					if (!(GamePad::GetInstance().IsDPadPressed(GamePad::DPad_Left) || GamePad::GetInstance().IsDPadPressed(GamePad::DPad_Right)))
						m_pPlayer->SetReplayState(Replaymovie::REPLAY_STOP);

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