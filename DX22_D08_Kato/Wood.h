#pragma once

#include "StageObject.h"

class Wood : public StageObject {
private:

public:
	Wood();
	~Wood() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};