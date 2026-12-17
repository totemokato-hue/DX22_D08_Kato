#include "GamePad.h"

// コンストラクタ
GamePad::GamePad()
    : m_pDirectInput(nullptr)
    , m_pDevice(nullptr)
    , m_hWnd(nullptr)
    , m_state{}
    , m_oldState{}
    , m_retryCount(0)
{
}

// デストラクタ
GamePad::~GamePad()
{
    Release();
}

// シングルトンインスタンス取得
GamePad& GamePad::GetInstance()
{
    static GamePad instance;
    return instance;
}

// 初期化処理
bool GamePad::Initialize(HINSTANCE hInstance, HWND hWnd)
{
    m_hWnd = hWnd;

    HRESULT hr = DirectInput8Create(
        hInstance,
        DIRECTINPUT_VERSION,
        IID_IDirectInput8,
        (void**)&m_pDirectInput,
        nullptr
    );

    if (FAILED(hr))
        return false;

    // ゲームパッド検索
    FindDevice();

    // ゲームパッドがなくても初期化成功とする
    return true;
}

// ゲームパッド検索
bool GamePad::FindDevice()
{
    if (m_pDirectInput == nullptr || m_pDevice != nullptr)
        return false;

    HRESULT hr = m_pDirectInput->EnumDevices(
        DI8DEVCLASS_GAMECTRL,
        EnumGamePadCallBack,
        this,
        DIEDFL_ATTACHEDONLY
    );

    return SUCCEEDED(hr) && m_pDevice != nullptr;
}

// デバイス列挙コールバック
BOOL CALLBACK GamePad::EnumGamePadCallBack(
    const DIDEVICEINSTANCE* instance,
    VOID* context
)
{
    GamePad* gamePad = static_cast<GamePad*>(context);

    IDirectInputDevice8* pDevice = nullptr;

    HRESULT hr = gamePad->m_pDirectInput->CreateDevice(
        instance->guidInstance,
        &pDevice,
        nullptr
    );

    if (FAILED(hr))
        return DIENUM_CONTINUE;

    // データ形式の設定
    hr = pDevice->SetDataFormat(&c_dfDIJoystick2);

    if (FAILED(hr))
    {
        pDevice->Release();
        return DIENUM_CONTINUE;
    }

    // 協調レベルの設定
    hr = pDevice->SetCooperativeLevel(
        gamePad->m_hWnd,
        DISCL_FOREGROUND | DISCL_NONEXCLUSIVE
    );

    if (FAILED(hr))
    {
        pDevice->Release();
        return DIENUM_CONTINUE;
    }

    gamePad->m_pDevice = pDevice;

    // 入力取得開始
    gamePad->m_pDevice->Acquire();

    return DIENUM_STOP;
}

// 更新処理
void GamePad::Update()
{
    // 前フレームの状態を保存
    m_oldState = m_state;

    // ゲームパッドが接続されていない場合
    if (m_pDevice == nullptr)
    {
        ZeroMemory(&m_state, sizeof(m_state));
        ZeroMemory(&m_oldState, sizeof(m_oldState));

        m_retryCount++;

        // 約30フレームごとに再検索
        if (m_retryCount >= 30)
        {
            m_retryCount = 0;
            FindDevice();
        }

        return;
    }

    HRESULT hr = m_pDevice->Poll();

    if (FAILED(hr))
    {
        hr = m_pDevice->Acquire();

        if (SUCCEEDED(hr))
            hr = m_pDevice->Poll();
    }

    // 入力取得失敗
    if (FAILED(hr))
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;

        ZeroMemory(&m_state, sizeof(m_state));
        ZeroMemory(&m_oldState, sizeof(m_oldState));
        return;
    }

    // 入力状態取得
    hr = m_pDevice->GetDeviceState(
        sizeof(DIJOYSTATE2),
        &m_state
    );

    if (FAILED(hr))
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;

        ZeroMemory(&m_state, sizeof(m_state));
        ZeroMemory(&m_oldState, sizeof(m_oldState));
    }
}

// 解放処理
void GamePad::Release()
{
    if (m_pDevice != nullptr)
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;
    }

    if (m_pDirectInput != nullptr)
    {
        m_pDirectInput->Release();
        m_pDirectInput = nullptr;
    }

    m_hWnd = nullptr;

    ZeroMemory(&m_state, sizeof(m_state));
    ZeroMemory(&m_oldState, sizeof(m_oldState));

    m_retryCount = 0;
}

// ボタンが押されているか
bool GamePad::IsPressed(int button) const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    if (button < 0 || button >= 128)
        return false;

    return (m_state.rgbButtons[button] & 0x80) != 0;
}

// ボタンが押された瞬間か
bool GamePad::IsTrigger(int button) const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    if (button < 0 || button >= 128)
        return false;

    return !(m_oldState.rgbButtons[button] & 0x80) &&
        (m_state.rgbButtons[button] & 0x80);
}

// ボタンが離された瞬間か
bool GamePad::IsRelease(int button) const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    if (button < 0 || button >= 128)
        return false;

    return (m_oldState.rgbButtons[button] & 0x80) &&
        !(m_state.rgbButtons[button] & 0x80);
}

// デッドゾーン処理
void GamePad::ApplyDeadZone(LONG& x, LONG& y) const
{
    if (abs(x) < DEAD_ZONE)
        x = 0;

    if (abs(y) < DEAD_ZONE)
        y = 0;
}

// 左スティックX軸
LONG GamePad::GetLeftStickX() const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    LONG x = m_state.lX;
    LONG y = m_state.lY;

    ApplyDeadZone(x, y);

    return x;
}

// 左スティックY軸
LONG GamePad::GetLeftStickY() const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    LONG x = m_state.lX;
    LONG y = m_state.lY;

    ApplyDeadZone(x, y);

    return y;
}

// 右スティックX軸
LONG GamePad::GetRightStickX() const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    LONG x = m_state.lRx;
    LONG y = m_state.lRy;

    ApplyDeadZone(x, y);

    return x;
}

// 右スティックY軸
LONG GamePad::GetRightStickY() const
{
    if (m_pDevice == nullptr)
    {
        return false;
    }

    LONG x = m_state.lRx;
    LONG y = m_state.lRy;

    ApplyDeadZone(x, y);

    return y;
}
