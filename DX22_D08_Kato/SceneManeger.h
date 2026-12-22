#pragma once

//＝＝＝インクルード＝＝＝
#include "Scene.h"
#include"Gimmick.h"
#include"GameClear.h"
#include"GameOver.h"
#include"SkyBox.h"
#include"WindUI.h"
#include "Wind.h"
#include "ControlGuide.h"

//＝＝＝前方宣言＝＝＝
class GameManager;
class SceneResult;
class Ground;
class Camera;
class Player;
class Model;
class ForcusPoint;
class TopCamera;
class CameraPlayer;
class CameraFollow;
class PowerGauge;
class Wall;
class Enemy;
class AnimeCamera;
class TimeMeter;
class HitStop;
class StageObject;
class CDebris;
class StageManager;
class EditorCamera;
class StageEditor;
class StageEditorUI;
struct ID3D11DepthStencilState;

constexpr int max_object = 100;

//＝＝＝列挙型＝＝＝
// 現在のシーン
enum class SceneType
{
	SCENE_TITLE,	// タイトル
	SCENE_GAME,		// ゲームプレイ
	SCENE_RESULT,	// 結果
	SCENE_REPLAY	//リプレイ
};

// シーン内の状態
enum SceneState
{
	F_CameraMode,
	R_CameraMode,
	L_CameraMode,
	ShotMode,
};

//＝＝＝クラス宣言＝＝＝
/**
* @brief シーンの管理
*/
class SceneManeger
{
public:
	//==================================================
	// コンストラクタ・デストラクタ
	//==================================================
	SceneManeger();		// コンストラクタ
	~SceneManeger();	// デストラクタ

	//==================================================
	// メンバ関数
	//==================================================
	void InitManeger();						// 初期化
	void Destructor();						// 終了
	void UpdateManeger();					// 更新
	void DrawManeger();						// 描画
	void ChangeScene(SceneType nextScene);	// シーン遷移
	int GetScene();							// シーン取得
	bool GetAnime();
private:
	//==================================================
	// メンバ変数
	//==================================================
	SceneType m_sceneType = SceneType::SCENE_GAME;	// 現在のシーン
	bool m_isFollowCamera = false;					// 追従カメラのフラグ
	int m_nScene = ShotMode;						// シーン
	GameManager* m_pGameManager;					// ゲームマネージャー
	SceneResult* m_pSceneResult;					// リザルトシーン
	Ground* m_pGround;								// 地面オブジェクト
	Camera* m_pCamera;								// ゲーム中に動かすカメラ
	Player* m_pPlayer;								// プレイヤーオブジェクト
	Model* m_pModel;								// モデル
	ForcusPoint* fPoint;							// 注視点
	TopCamera* m_tCamera;							// カメラ
	CameraPlayer* m_pPlayerCamera;					// 発射前のカメラ
	CameraFollow* m_pFollowCamera;					// 発射後のカメラ
	PowerGauge* m_pPowerGauge;						// パワーゲージのポインタ
	ID3D11DepthStencilState* pUIDepthState;			// UI用深度テストの設定のポインタ
	Wall* m_pWall;									// 壁オブジェクト
	Enemy* m_pEnemy;								// 敵オブジェクト
	Gimmick* m_pTrampoline[3];						// ギミック　トランポリン
	Gimmick* m_pFireHydrant;						// ギミック　消火栓
	AnimeCamera* m_aCamera;							// アニメーションカメラ
	TimeMeter* m_timeMeter;							// タイムメーター
	HitStop* m_pHitStop;                            // ヒットストップ
	StageObject* m_pStageObject[max_object];		// オブジェクト
	GameClearUI* m_GameClearUI;						// ゲームクリアUI
	GameOverUI* m_GameOverUI;						// ゲームオーバーUI
	SkyBox* m_pSkyBox;								// スカイボックス
	WindUI* m_pWind;								// 風UI
	Wind* m_pWindSystem = nullptr;					// 風の管理
	CDebris* m_pDebris;								// 破片
	StageManager* m_pStageManager = nullptr;		// ステージマネージャー
	StageEditor* m_pStageEditor = nullptr;			// ステージエディター
	ControlGuide* m_pControlGuide = nullptr;		// 操作説明UI
	EditorCamera* m_pEditorCamera = nullptr;		// ステージエディター
	StageEditorUI* m_pStageEditorUI = nullptr;		// ステージエディターUI
	bool m_AnimeStep;								// 開始演出のフラグ
	int m_cameraPattern = 1;						// カメラ演出パターン
	float m_currentTime;                            // 現在の時間
	float m_prevTime;                               // 前の時間
	float m_deltaTime;                              // 経過時間
	bool GameClear;									// ゲームがクリアされているかどうか
	bool m_replay;									// リプレイフラグ
	bool m_waitDebris;								// 破片演出の終了待ち
	bool m_debrisCreated;							// 破片が既に生成されたか
	int SelectNumber;								// ゲームクリアセレクト
	bool DrawContoller;								// 操作方法を描くか
	bool m_isEditMode = false;						// 編集モード
	bool m_oldEditorMouse = false;					// マウス入力
	DirectX::XMFLOAT3 m_editorHitPos{};				// 地面との交点
	bool m_editorHasHit = false;					// 交点フラグ

	//==================================================
	// メンバ関数
	//==================================================
	void UIDepthInit();		// UI用深度テストの初期化
	void UIDraw();			// UIの表示
	void RestartGame();		// リスタート
	void UpdateEditor();	// ステージエディター更新
	void DrawEditor();		// ステージエディター描画
};
