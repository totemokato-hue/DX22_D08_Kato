#pragma once

#include "StageObject.h"

class Suberidai : public StageObject {
private:

public:
	Suberidai();
	~Suberidai() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};