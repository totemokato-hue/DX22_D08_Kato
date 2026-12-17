#pragma once

#include <DirectXMath.h>
#include "Texture.h"

class ControlGuide
{
public:
    ControlGuide();
    ~ControlGuide();

    void Draw();

    // 表示位置の設定
    void SetPos(float x, float y);

    // 表示サイズの設定
    void SetSize(float width, float height);

    // 表示・非表示の設定
    void SetVisible(bool visible);

private:
    Texture* m_pTexture;

    DirectX::XMFLOAT2 m_pos;
    DirectX::XMFLOAT2 m_size;

    bool m_isVisible;
};