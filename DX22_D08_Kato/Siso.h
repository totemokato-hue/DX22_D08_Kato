#pragma once

#include "StageObject.h"

class Siso : public StageObject {
private:

public:
	Siso();
	~Siso() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};