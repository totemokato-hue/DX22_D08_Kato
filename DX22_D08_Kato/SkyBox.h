#pragma once

#include <DirectXMath.h>
#include "Geometory.h"
#include "Texture.h"

class SkyBox
{
public:
    SkyBox();
    ~SkyBox();

    void Draw();

    void SetPos(float x, float y, float z);
    void SetScale(float x, float y, float z);
    void SetOffsetY(float offsetY);

private:
    Texture* m_pTex;

    DirectX::XMFLOAT3 m_pos;
    DirectX::XMFLOAT3 m_Scale;
    float m_offsetY = 0.0f;
    bool m_loaded;
};