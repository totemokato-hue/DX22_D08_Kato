#include "HitStop.h"

//コンストラクタ
HitStop::HitStop()
	: hitStopDuration  (0.0f)
	, hitStopTimer     (0.0f)
	, isHitStopActive  (false) 
{
}

//デストラクタ
HitStop::~HitStop() 
{
}

//ヒットストップ開始
void HitStop::StartHitStop(float duration) {
	hitStopDuration = duration;
	hitStopTimer = 0.0f;
	isHitStopActive = true;
}

//更新処理
void HitStop::Update(float deltaTime)
{
	if (isHitStopActive) {
		hitStopTimer += deltaTime;
		if (hitStopTimer >= hitStopDuration) {
			isHitStopActive = false;
		}
	}
}

//ヒットストップフラグ
bool HitStop::IsHitStopActive() const
{
	return isHitStopActive;
}