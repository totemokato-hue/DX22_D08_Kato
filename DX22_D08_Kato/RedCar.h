#pragma once

#include "StageObject.h"

class RedCar : public StageObject {
private:

public:
	RedCar();
	~RedCar() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};