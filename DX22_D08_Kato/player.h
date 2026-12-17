
#pragma once

//＝＝＝インクルード＝＝＝
#include <DirectXMath.h>
#include <vector>

#include "Shader.h"
#include "MeshBuffer.h"
#include "Model.h"
#include "camera.h"
#include "Collision.h"
#include "GamePad.h"
#include "Wind.h"

//リプレイ中ステート
enum Replaymovie
{
	REPLAY_PLAY,		//通常再生
	REPLAY_STOP,		//停止
	REPLAY_FASTFORWARD, //早送り
	REPLAY_REWIND,		//逆再生
};

//＝＝＝クラス宣言＝＝＝
class SceneManeger;

class Player
{
public:
	//==================================================
	// コンストラクタ・デストラクタ
	//==================================================
	Player();
	~Player();

	//==================================================
	// 基本処理
	//==================================================
	/**
	* @brief	初期化処理
	*/
	void initialize();

	/**
	* @brief	更新処理
	*/
	void Update();

	/**
	* @brief	描画処理
	*/
	void Draw();

	//==================================================
	// 固有処理
	//==================================================
	/**
	* @brief	接触処理
	*/
	void Hit();

	/**
	* @brief	トランポリンによる反発処理
	* @param	trampoline トランポリンの当たり判定
	* @param	oldPos 移動前の座標
	* @return	処理結果
	*/
	bool Bounce(
		const Collision::Box& trampoline,
		const DirectX::XMFLOAT3& oldPos
	);

	/**
	* @brief	消火栓による移動方向の変更
	* @param	angle 変更に使用する角度
	* @return	処理結果
	*/
	bool ChangeDirection(float angle);

	void Replay(float x,float y,float z);

	//==================================================
	// 発射ステート別更新処理
	//==================================================
	/**
	* @brief	待機中の更新処理
	*/
	void UpdateIdle();

	/**
	* @brief	発射角度の調整処理
	*/
	void UpdateAngle();

	/**
	* @brief	発射パワーの調整処理
	*/
	void UpdatePower();

	/**
	* @brief	発射時の更新処理
	*/
	void UpdateShot();

	/**
	* @brief	発射後の移動更新処理
	*/
	void UpdateMove();

	//==================================================
	// 予測軌道描画処理
	//==================================================
	/**
	* @brief	現在の発射パワーによる予測軌道の描画
	*/
	void DrawPrediction();

	/**
	* @brief	最大パワーによる予測軌道の描画
	*/
	void MaxDrawPrediction();

	//==================================================
	// セッター
	//==================================================
	/**
	* @brief	座標のセッター
	* @param	x X座標
	* @param	y Y座標
	* @param	z Z座標
	*/
	void SetPos(float x, float y, float z);

	/**
	* @brief	シーンマネージャーのセッター
	* @param	manager シーンマネージャーのポインター
	*/
	void SetSceneManeger(SceneManeger* manager);

	/**
	* @brief	カメラのセッター
	* @param	pCamera カメラのポインター
	*/
	void SetCamera(Camera* pCamera);

	/**
	* @brief	ゲームパッドのセッター
	* @param	pGamePad ゲームパッドのポインター
	*/
	void SetGamePad(GamePad* pGamePad);

	/**
	* @brief プレイヤーに影響する風を設定する。
	* @param pWind 風クラスへのポインタ
	*/
	void SetWind(const Wind* pWind);

	void SetReplayState(Replaymovie state) { m_replayState = state; }

	

	//==================================================
	// ゲッター
	//==================================================
	/**
	* @brief	発射ステートのゲッター
	* @return	現在の発射ステート
	*/
	int GetScene() const;

	/**
	* @brief	座標のゲッター
	* @return	現在の座標
	*/
	DirectX::XMFLOAT3 GetPos() const { return m_pos; }


	DirectX::XMFLOAT3 GetHitPos() const { return m_hitpos; }

	int GetState() { return m_shotStep; }

	/**
	* @brief	移動量のゲッター
	* @return	現在の移動量
	*/
	DirectX::XMFLOAT3 GetVelocity() const;

	/**
	* @brief	当たり判定のゲッター
	* @return	当たり判定ボックス
	*/
	const Collision::Box& GetCollisionBox() const
	{
		return m_collision;
	}

	/**
	* @brief	パワーゲージのゲッター
	* @return	現在のパワーゲージの値
	*/
	float GetPower() const { return m_time; }

	/**
	* @brief	飛行距離の取得
	* @return	飛行距離
	*/
	float GetflyLength();

	/**
	* @brief	カメラ用の予測軌道座標の取得
	* @return	予測軌道上の座標列
	*/
	std::vector<DirectX::XMFLOAT3>
		GetCameraPredictionPoints() const;

	Replaymovie GetReplayState() { return m_replayState; }




	//==================================================
	// 判定処理
	//==================================================
	/**
	* @brief	空中判定
	* @retval	true 空中にいる
	* @retval	false 地上にいる
	*/
	bool IsFlying() const;

	/**
	* @brief	照準中判定
	* @retval	true 照準中
	* @retval	false 照準中ではない
	*/
	bool IsAiming() const;

	/**
	* @brief	発射角度調整中判定
	* @retval	true 調整中
	* @retval	false 調整中ではない
	*/
	bool IsAngleAdjusting() const;

	/**
	* @brief	接触判定
	* @retval	true 接触している
	* @retval	false 接触していない
	*/
	bool GetHit();

	bool GetReplay();
private:
	//==================================================
	// 型定義
	//==================================================
	/**
	* @brief	予測線用のモデル情報
	*/
	struct PredictArrow
	{
		Model* model = nullptr;	// 矢印モデル
		float minY = 0.0f;		// Y方向の最小座標
		float maxY = 1.0f;		// Y方向の最大座標
		float centerX = 0.0f;	// X方向の中心座標
		float centerZ = 0.0f;	// Z方向の中心座標
	};

	

	//==================================================
	// メンバー変数
	//==================================================
	// 定数
	static constexpr float COLLISION_WIDTH = 1.0f;	// 当たり判定のX幅
	static constexpr float COLLISION_HEIGHT = 2.5f;	// 当たり判定のY幅
	static constexpr float COLLISION_DEPTH = 1.0f;	// 当たり判定のZ幅

	// ステート
	int m_shotStep;					// 発射ステート
	Replaymovie m_replayState;		//リプレイステート

	// 物理情報
	DirectX::XMFLOAT3 m_pos;			// 現在座標
	DirectX::XMFLOAT3 m_startpos;		// 開始時座標
	DirectX::XMFLOAT3 m_hitpos;		// 接触時の座標
	DirectX::XMFLOAT3 m_move;		// 現在の移動量
	DirectX::XMFLOAT3 m_oldmove;		// 前回の移動量
	DirectX::XMFLOAT3 m_rotate;		// 回転角度
	Collision::Box m_collision;		// 当たり判定ボックス
	bool m_isStop;					// 停止フラグ
	bool m_isHit;					// 接触フラグ
	int m_flyFrame;					// 飛行フレーム数
	int m_totalFrame;				// 全体の飛行フレーム数

	// 発射情報
	DirectX::XMFLOAT3 basePos;		// 発射方向の基準座標
	float m_angle;					// 発射角度
	float m_shotPower;				// 発射の強さ
	float m_rotateset;				// 左右の回転角度の増減量
	float m_time;					// パワーゲージの現在値
	bool plus;						// ゲージ増加・減少の切り替え
	bool m_Replay;					//リトライ中かどうか
	// 描画情報
	Model* m_pModel;				// プレイヤーモデル
	float m_tilt;					// モデルの傾き
	Model::AnimeNo m_idleAnime = Model::ANIME_NONE;		// 待機アニメーション
	Model::AnimeNo m_chargeAnime = Model::ANIME_NONE;	// チャージアニメーション

	PredictArrow m_arrowBody;		// 途中の矢印
	PredictArrow m_arrowHead;		// 終端の矢印
	Model* m_pLandingCircle = nullptr;	// 着地点サークル
	DirectX::XMFLOAT3 m_cRotate;		// サークルの回転

	// 外部参照
	SceneManeger* m_Maneger;			// シーンマネージャー
	Camera* m_pCamera;				// 追従カメラ
	GamePad* m_pGamePad;				// ゲームパッド
	const Wind* m_pWind = nullptr; // 風の情報


	//==================================================
	// 読み込み処理
	//==================================================
	/**
	* @brief	予測線用モデルの読み込み
	* @param	arrow 読み込み結果を格納するモデル情報
	* @param	path モデルファイルのパス
	*/
	void LoadPredictModel(PredictArrow& arrow, const char* path);

	//==================================================
	// 内部更新処理
	//==================================================
	/**
	* @brief	アニメーションの更新処理
	*/
	void UpdateAnimation();

	/**
	* @brief	当たり判定の更新処理
	*/
	void UpdateCollision();

	//==================================================
	// 内部描画処理
	//==================================================
	/**
	* @brief	予測軌道モデルの描画
	* @param	points 予測軌道上の座標列
	* @param	color 描画色（RGBA）
	*/
	void DrawPredictModel(
		const std::vector<DirectX::XMFLOAT3>& points,
		const DirectX::XMFLOAT4& color
	);

	/**
	* @brief	指定区間の矢印モデルの描画
	* @param	arrow 描画するモデル情報
	* @param	start 区間の開始座標
	* @param	end 区間の終了座標
	* @param	color 描画色（RGBA）
	*/
	void DrawArrowPart(
		const PredictArrow& arrow,
		const DirectX::XMFLOAT3& start,
		const DirectX::XMFLOAT3& end,
		const DirectX::XMFLOAT4& color
	);

	/**
	* @brief	着地点サークルの描画
	* @param	power 発射の強さ
	*/
	void DrawLandingCircle(float power);

	//==================================================
	// 計算処理
	//==================================================
	/**
	* @brief	発射時の初速度の計算
	* @param	power 発射の強さ
	* @return	発射時の初速度ベクトル
	*/
	DirectX::XMFLOAT3 GetShotVelocity(float power) const;

	/**
	* @brief	予測軌道上の座標列の計算
	* @param	power 発射の強さ
	* @param	toLanding 接地直前まで計算するか
	* @return	予測軌道上の座標列
	*/
	std::vector<DirectX::XMFLOAT3> CalculatePredictionPoints(
		float power,
		bool toLanding = false
	) const;

	/**
	* @brief	予測着地点の取得
	* @param	power 発射の強さ
	* @param	landingPos 予測着地点の格納先
	* @return	取得結果
	*/
	bool GetLandingPosition(
		float power,
		DirectX::XMFLOAT3& landingPos
	) const;
};
