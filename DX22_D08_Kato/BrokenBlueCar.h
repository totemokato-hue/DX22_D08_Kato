#pragma once

#include "StageObject.h"

class BrokenBlueCar : public StageObject {
private:

public:
	BrokenBlueCar();
	~BrokenBlueCar() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};