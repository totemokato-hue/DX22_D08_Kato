#pragma once

#include "StageObject.h"

class Paul : public StageObject {
private:

public:
	Paul();
	~Paul() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};