#pragma once

#include "StageObject.h"

class UPaul : public StageObject {
private:

public:
	UPaul();
	~UPaul() override;

	void SetPos(float x, float y, float z) override;
	void SetScale(float x, float y, float z) override;
};