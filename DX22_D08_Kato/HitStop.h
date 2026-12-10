#pragma once

class HitStop {

private:
	float hitStopDuration;
	float hitStopTimer;
	bool isHitStopActive;
		
public:
	//コンストラクタ
	HitStop();

	//デストラクタ
	~HitStop();

	//ヒットストップの開始
	void StartHitStop(float duration);

	//更新処理
	void Update(float deltaTime);

	//ヒットストップフラグ
	bool IsHitStopActive() const;

	//ヒットストップの進行度を取得
	float GetProgress() const;
};