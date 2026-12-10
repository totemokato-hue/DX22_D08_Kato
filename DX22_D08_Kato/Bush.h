#pragma once

#include "StageObject.h"

class Bush : public StageObject {
private:

public:
	Bush();
	~Bush() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};