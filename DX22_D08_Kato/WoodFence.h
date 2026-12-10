#pragma once

#include "StageObject.h"

class WoodFence : public StageObject {
private:

public:
	WoodFence();
	~WoodFence() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};