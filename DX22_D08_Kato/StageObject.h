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

    // 配置前のモデル描画（当たり判定の描画なし）
    void DrawPreview(float opacity = 0.45f);

    virtual void SetPos(float x, float y, float z);
    virtual void SetScale(float x, float y, float z);
    void SetRotate(float x, float y, float z);

    const Collision::Box& GetCollisionBox()
    {
        return m_collision;
    }

private:
    // 通常描画・プレビュー描画の共通処理
    void DrawModel(bool preview, float opacity);
};
