#pragma once

#include "StageObject.h"

class BlueCar : public StageObject {
private:

public:
	BlueCar();
	~BlueCar() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};