#pragma once

#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Collision.h"
#include "Model.h"

class StageObject
{
protected:
    DirectX::XMFLOAT3 m_pos;
    DirectX::XMFLOAT3 m_scale;
    DirectX::XMFLOAT3 m_rotate;
    Collision::Box m_collision;
    Model* m_pModel;

public:
    StageObject(const char* modelname);
    virtual ~StageObject();

    virtual void Update();
    virtual void Draw();

    virtual void SetPos(float x, float y, float z);
    virtual void SetScale(float x, float y, float z);
    void SetRotate(float x, float y, float z);

    

    const Collision::Box& GetCollisionBox()
    {
        return m_collision;
    }
};