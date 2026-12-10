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

float HitStop::GetProgress() const
{
	if (hitStopDuration <= 0.0f)
	{
		return 1.0f;
	}

	float t = hitStopTimer / hitStopDuration;

	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	return t;
}
