#pragma once

#include "StageObject.h"

class RedHouse : public StageObject {
private:

public:
	RedHouse();
	~RedHouse() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};