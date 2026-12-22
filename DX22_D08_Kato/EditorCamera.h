/**
* @file     EditorCamera.h
* @brief    ステージ編集用カメラ
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "Camera.h"
#include <Windows.h>

class EditorCamera : public Camera
{
public:
    EditorCamera();
    ~EditorCamera() override;

    // 初期化
    void Reset();

    // 更新処理
    void Update() override;

    // マウスからレイを生成
    bool GetMouseRay(
        DirectX::XMFLOAT3& origin,
        DirectX::XMFLOAT3& direction
    );

private:
    float m_yaw;
    float m_pitch;
    float m_moveSpeed;
    float m_rotateSpeed;

    POINT m_oldMouse;
    bool m_rightDragging;

    // ゲームウィンドウ取得
    HWND GetWindowHandle();
};