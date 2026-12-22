/**
* @file     EditorCamera.cpp
* @brief    ステージ編集用カメラ
*/

//＝＝＝インクルード＝＝＝
#include "EditorCamera.h"
#include "DirectX.h"
#include "Input.h"
#include <cmath>

using namespace DirectX;

// コンストラクタ
EditorCamera::EditorCamera()
    : m_yaw(0.0f)
    , m_pitch(0.0f)
    , m_moveSpeed(0.2f)
    , m_rotateSpeed(0.005f)
    , m_oldMouse{}
    , m_rightDragging(false)
{
    Reset();
}

// デストラクタ
EditorCamera::~EditorCamera()
{
}

// 初期化
void EditorCamera::Reset()
{
    m_pos = { 0.0f, 12.0f, -15.0f };
    m_up = { 0.0f, 1.0f, 0.0f };

    m_yaw = 0.0f;
    m_pitch = -0.35f;

    m_near = 0.1f;
    m_far = 1000.0f;

    m_rightDragging = false;

    m_look =
    {
        m_pos.x,
        m_pos.y + sinf(m_pitch),
        m_pos.z + cosf(m_pitch)
    };
}

// ゲームウィンドウ取得
HWND EditorCamera::GetWindowHandle()
{
    if (!GetSwapChain())
        return nullptr;

    DXGI_SWAP_CHAIN_DESC desc{};

    if (FAILED(GetSwapChain()->GetDesc(&desc)))
        return nullptr;

    return desc.OutputWindow;
}

// 更新処理
void EditorCamera::Update()
{
    HWND hWnd = GetWindowHandle();

    if (!hWnd)
        return;

    // 非アクティブ時は操作しない
    if (GetForegroundWindow() != hWnd)
    {
        m_rightDragging = false;
        return;
    }

    POINT mouse{};

    if (!GetCursorPos(&mouse))
        return;

    // 右クリックによる視点操作
    bool rightPressed =
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;

    if (rightPressed && m_rightDragging)
    {
        float dx =
            static_cast<float>(mouse.x - m_oldMouse.x);

        float dy =
            static_cast<float>(mouse.y - m_oldMouse.y);

        m_yaw += dx * m_rotateSpeed;
        m_pitch -= dy * m_rotateSpeed;
    }

    m_rightDragging = rightPressed;
    m_oldMouse = mouse;

    // 真上・真下を向きすぎないように制限
    if (m_pitch > 1.5f)
        m_pitch = 1.5f;

    if (m_pitch < -1.5f)
        m_pitch = -1.5f;

    // カメラの前方向
    XMVECTOR forward = XMVectorSet(
        sinf(m_yaw) * cosf(m_pitch),
        sinf(m_pitch),
        cosf(m_yaw) * cosf(m_pitch),
        0.0f
    );

    // カメラの右方向
    XMVECTOR right = XMVectorSet(
        cosf(m_yaw),
        0.0f,
        -sinf(m_yaw),
        0.0f
    );

    XMVECTOR up =
        XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    XMVECTOR move = XMVectorZero();

    // 前後左右移動
    if (IsKeyPress('W'))
        move = XMVectorAdd(move, forward);

    if (IsKeyPress('S'))
        move = XMVectorSubtract(move, forward);

    if (IsKeyPress('D'))
        move = XMVectorAdd(move, right);

    if (IsKeyPress('A'))
        move = XMVectorSubtract(move, right);

    // 上昇・下降
    if (IsKeyPress('E'))
        move = XMVectorAdd(move, up);

    if (IsKeyPress('Q'))
        move = XMVectorSubtract(move, up);

    // 移動速度
    float speed = m_moveSpeed;

    if (IsKeyPress(VK_SHIFT))
        speed *= 3.0f;

    // 斜め移動時の速度を補正
    if (XMVectorGetX(XMVector3LengthSq(move)) > 0.0f)
    {
        move = XMVector3Normalize(move);
        move = XMVectorScale(move, speed);
    }

    // 座標更新
    XMVECTOR pos = XMLoadFloat3(&m_pos);

    pos = XMVectorAdd(pos, move);

    XMStoreFloat3(&m_pos, pos);

    // 注視点更新
    XMStoreFloat3(
        &m_look,
        XMVectorAdd(pos, forward)
    );

    // 描画領域に合わせてアスペクト比を設定
    D3D11_VIEWPORT viewport{};
    UINT count = 1;

    GetContext()->RSGetViewports(&count, &viewport);

    if (count > 0 && viewport.Height > 0.0f)
        m_aspect = viewport.Width / viewport.Height;
}

// マウスからレイを生成
bool EditorCamera::GetMouseRay(
    XMFLOAT3& origin,
    XMFLOAT3& direction)
{
    HWND hWnd = GetWindowHandle();

    if (!hWnd || GetForegroundWindow() != hWnd)
        return false;

    POINT mouse{};
    RECT rect{};

    if (!GetCursorPos(&mouse))
        return false;

    if (!ScreenToClient(hWnd, &mouse))
        return false;

    if (!GetClientRect(hWnd, &rect))
        return false;

    float width = static_cast<float>(
        rect.right - rect.left);

    float height = static_cast<float>(
        rect.bottom - rect.top);

    if (width <= 0.0f || height <= 0.0f)
        return false;

    // ウィンドウ外は判定しない
    if (mouse.x < 0 || mouse.x >= width ||
        mouse.y < 0 || mouse.y >= height)
    {
        return false;
    }

    // ビューポート取得
    D3D11_VIEWPORT viewport{};
    UINT count = 1;

    GetContext()->RSGetViewports(&count, &viewport);

    if (count == 0 ||
        viewport.Width <= 0.0f ||
        viewport.Height <= 0.0f)
    {
        return false;
    }

    float mouseX = viewport.TopLeftX +
        mouse.x * viewport.Width / width;

    float mouseY = viewport.TopLeftY +
        mouse.y * viewport.Height / height;

    // 転置していない行列を使用
    XMFLOAT4X4 view = GetViewMatrix(false);
    XMFLOAT4X4 proj = GetProjectionMatrix(false);

    XMMATRIX V = XMLoadFloat4x4(&view);
    XMMATRIX P = XMLoadFloat4x4(&proj);
    XMMATRIX W = XMMatrixIdentity();

    // ニアクリップ側
    XMVECTOR nearPoint = XMVector3Unproject(
        XMVectorSet(mouseX, mouseY, 0.0f, 1.0f),
        viewport.TopLeftX,
        viewport.TopLeftY,
        viewport.Width,
        viewport.Height,
        0.0f,
        1.0f,
        P, V, W
    );

    // ファークリップ側
    XMVECTOR farPoint = XMVector3Unproject(
        XMVectorSet(mouseX, mouseY, 1.0f, 1.0f),
        viewport.TopLeftX,
        viewport.TopLeftY,
        viewport.Width,
        viewport.Height,
        0.0f,
        1.0f,
        P, V, W
    );

    // レイの始点
    XMStoreFloat3(&origin, nearPoint);

    // レイの方向
    XMStoreFloat3(
        &direction,
        XMVector3Normalize(
            XMVectorSubtract(farPoint, nearPoint)
        )
    );

    return true;
}