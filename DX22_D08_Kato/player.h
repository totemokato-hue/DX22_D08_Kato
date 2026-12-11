#pragma once

#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Model.h"
#include "camera.h"
#include "Collision.h"
#include <vector>
#include "GamePad.h"

class SceneManeger;
class Player {
private:
	Model* m_pModel;                 // プレイヤーモデル
	// アニメーション番号
	Model::AnimeNo m_idleAnime = Model::ANIME_NONE;
	Model::AnimeNo m_chargeAnime = Model::ANIME_NONE;
	void UpdateAnimation();			 // アニメーション更新
	SceneManeger* m_Maneger;		 //マネージャー
	Camera* m_pCamera;               // 追従カメラ
	GamePad* m_pGamePad;             // ゲームパッド
	DirectX::XMFLOAT3 m_pos;         // 現在座標
	DirectX::XMFLOAT3 m_hitpos;      // 接触時の座標
	DirectX::XMFLOAT3 m_move;        // 現在の移動量
	DirectX::XMFLOAT3 m_oldmove;     // 前回の移動量
	DirectX::XMFLOAT3 m_rotate;      // 回転角度
	DirectX::XMFLOAT3 m_cRotate;	 //サークルの回転
	DirectX::XMFLOAT3 basePos;       // 発射方向の基準座標
	float m_tilt;                    // モデルの傾き
	float m_angle;                   // 発射角度
	bool m_isStop;                   // 停止フラグ
	bool m_isHit;                    // 接触フラグ
	int m_shotStep;                  // 発射ステート
	float m_shotPower;               // 発射の強さ
	float m_rotateset;               // 左右の回転角度の増減量
	/*float m_Scale[3];*/
	float m_time;                    // パワーゲージの現在値
	bool plus;                       // ゲージ増加・減少の切り替え
	Collision::Box m_collision;      // 当たり判定ボックス
	int m_flyFrame;					 //何フレーム飛んでいるか
	int m_totalFrame;				 //全体で何フレーム飛んでいるか
	// 当たり判定のサイズ
	static constexpr float COLLISION_WIDTH = 1.0f;
	static constexpr float COLLISION_HEIGHT = 2.5f;
	static constexpr float COLLISION_DEPTH = 1.0f;

public:
	//==================================================
	// コンストラクタ・デストラクタ
	//==================================================
	
	// * @brief モデルの読み込みとメンバーの初期化を行う。
	
	Player();

	
	 // * @brief プレイヤーと予測線のモデルを解放する。
	 
	~Player();

	//==================================================
	// 初期化・基本処理
	//==================================================
	
	 // * @brief プレイヤーの位置、移動量、発射状態などを初期状態に戻す。
	 
	void initialize();

	
	// * @brief 発射ステートに応じた毎フレームの更新処理を行う。
	 
	void Update();

	
	// * @brief プレイヤーモデル、予測線、デバッグ用当たり判定を描画する。
	 
	void Draw();

	//==================================================
	// 設定・情報取得
	//==================================================
	
	/* * @brief 参照するカメラを設定する。
	 * @param pCamera カメラへのポインタ*/
	 
	void SetCamera(Camera* pCamera);

	
	/* * @brief プレイヤーの座標を設定する。
	   * @param x X座標
	   * @param y Y座標
	   * @param z Z座標*/
	
	void SetPos(float x, float y, float z);

	//ゲームパッドのポインタを設定する
	void SetGamePad(GamePad* pGamePad);

	/* * @brief 現在のプレイヤー座標を取得する。
	   * @return プレイヤーの座標*/
	
	DirectX::XMFLOAT3 GetPos() { return m_pos; }

	
	 /* @brief パワーゲージの現在値を取得する。
	  * @return パワーゲージの値（m_time）*/
	 
	float GetPower() { return m_time; }

	
	 /* @brief 現在の発射ステートを取得する。
	  * @return 発射ステートの値*/
	int GetScene();

	
	 /* @brief 現在の移動量を取得する。
	  * @return 現在の移動量ベクトル*/
	DirectX::XMFLOAT3 GetVelocity() const;

	
	 /* @brief プレイヤーの当たり判定ボックスを取得する。
	  * @return 当たり判定ボックスへの定数参照*/
	 
	const Collision::Box& GetCollisionBox() { return m_collision; }

	
	 /* @brief 移動ステートにあるかを判定する。
	  * @return 移動ステートの場合は true（接地状態とは独立）*/
	bool IsFlying() const;

	
	 /* @brief 発射前の待機・角度調整・パワー調整中かを判定する。
	  * @return 発射前のステートの場合は true*/
	 
	bool IsAiming() const;

	//==================================================
	// 発射ステート別の更新処理
	//==================================================
	
	 // * @brief 待機中の入力を処理し、角度調整へ遷移する。
	
	void UpdateIdle();

	
	// * @brief 入力に応じて発射角度、向き、発射方向の基準座標を更新する。
	 
	void UpdateAngle();

	// * @brief パワーゲージと発射の強さを更新し、入力に応じてステートを切り替える。
	 
	void UpdatePower();

	
	// * @brief 発射時の移動量を設定し、移動ステートへ遷移する。
	 
	void UpdateShot();

	// * @brief 重力、移動、傾き、接地判定、当たり判定の中心を更新する。
	 
	void UpdateMove();

	//==================================================
	// 接触処理
	//==================================================
	
	// * @brief 接触フラグを立て、接触時の座標を保存する。
	 
	void Hit();

	//==================================================
	// 予測軌道の描画
	//==================================================
	
	// * @brief 現在の発射パワーに応じた通常の予測軌道を描画する。

	void DrawPrediction();

	
	// * @brief 最大パワーとして指定した値で予測軌道を描画する。
	 
	void MaxDrawPrediction();

	/*void SetScale(float x, float y, float z);*/
	
	//予測線の座標をカメラに渡す
	std::vector<DirectX::XMFLOAT3>
		GetCameraPredictionPoints() const;
	//角度調整中かの判定
	bool IsAngleAdjusting() const;

	void SetSceneManeger(SceneManeger* manager);

	// トランポリン
	bool Bounce(
		const Collision::Box& trampoline,
		const DirectX::XMFLOAT3& oldPos
	);

	// 消火栓
	bool ChangeDirection(float angle);

	//Hitしたか判定
	bool GetHit();

	float GetflyLength();
private:
	// 予測線用のモデル情報
	struct PredictArrow
	{
		Model* model = nullptr;  // 矢印モデル
		float minY = 0.0f;       // Y方向の最小座標
		float maxY = 1.0f;       // Y方向の最大座標
		float centerX = 0.0f;    // X方向の中心座標
		float centerZ = 0.0f;    // Z方向の中心座標
	};

	PredictArrow m_arrowBody; // 途中の矢印
	PredictArrow m_arrowHead; // 終端の矢印

	// 着地点のサークルモデル
	Model* m_pLandingCircle = nullptr;

	// 予測着地点の取得
	bool GetLandingPosition(
		float power,
		DirectX::XMFLOAT3& landingPos) const;

	// 着地点サークルの描画
	void DrawLandingCircle(float power);

	//==================================================
	// 発射速度・予測軌道の計算
	//==================================================
	
	 /* @brief 発射方向とパワーから初速度を計算する。
	  * @param power 発射の強さ
	  * @return 発射時の初速度ベクトル*/
	DirectX::XMFLOAT3 GetShotVelocity(float power) const;

	 /* @brief 重力を考慮して予測軌道上の座標列を計算する。
	 * @param power 発射の強さ
	 * @param toLanding true の場合は接地直前まで、false の場合は通常の表示範囲
	 * @return 予測軌道上の座標列*/
	std::vector<DirectX::XMFLOAT3> CalculatePredictionPoints(float power, bool toLanding = false) const;

	//==================================================
	// 予測線モデルの処理
	//==================================================
	
	 /* @brief 予測線用のモデルを読み込み、頂点から長さと中心を取得する。
	  * @param arrow 読み込み結果を格納する予測線モデル情報
	  * @param path モデルファイルのパス*/

	void LoadPredictModel(PredictArrow& arrow, const char* path);

	
	/* @brief 予測軌道に沿って途中と終端の矢印モデルを配置・描画する。
	 * @param points 予測軌道上の座標列
	 * @param color 矢印の描画色（RGBA*/
	 
	void DrawPredictModel(const std::vector<DirectX::XMFLOAT3>& points, const DirectX::XMFLOAT4& color);

	
	 /* @brief 指定区間に合わせて矢印モデルを変形・配置して描画する。
	  * @param arrow 描画する矢印モデル情報
	  * @param start 区間の開始座標
	  * @param end 区間の終了座標
	  * @param color 矢印の描画色（RGBA*/
	void DrawArrowPart(const PredictArrow& arrow, const DirectX::XMFLOAT3& start, const DirectX::XMFLOAT3& end, const DirectX::XMFLOAT4& color);



	

	//==================================================
	// 当たり判定の更新
	//==================================================

	// * @brief 当たり判定を更新する（宣言のみ。提供された CPP に実装なし）。
	 
	void UpdateCollision();
};
