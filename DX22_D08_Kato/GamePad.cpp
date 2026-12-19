#include "GamePad.h"

//==== コンストラクタ ====
GamePad::GamePad()
    : m_pDirectInput (nullptr)
    , m_pDevice      (nullptr)
    , m_hWnd         (nullptr)
    , m_state        {}
    , m_oldState     {}
    , m_retryCount   (0)
{
}

//==== デストラクタ ====
GamePad::~GamePad()
{
    Release();
}

//==== シングルトンインスタンス取得 ====
GamePad& GamePad::GetInstance()
{
    static GamePad instance;
    return instance;
}

//==== 入力状態を初期化 ====
void GamePad::ClearState()
{
    ZeroMemory(&m_state, sizeof(m_state));
    ZeroMemory(&m_oldState, sizeof(m_oldState));
}

//==== 初期化処理 ====
bool GamePad::Initialize(HINSTANCE hInstance, HWND hWnd)
{
    // 複数回初期化された場合は解放
    Release();

    // ウィンドウハンドルを保存
    m_hWnd = hWnd;

    // DirectInputの初期化
    HRESULT hr = DirectInput8Create(
        hInstance,                //アプリケーションのインスタンスハンドル
        DIRECTINPUT_VERSION,      //DirectInputのバージョン
        IID_IDirectInput8,        //DirectInput8のインターフェースID
        (void**)&m_pDirectInput,  //DirectInput8のインターフェースポインタ
        nullptr                   //COMの所有権を持たない
    );

    if (FAILED(hr))
    {
        Release();
        return false;
    }

    // ゲームパッド検索
    FindDevice();

    // ゲームパッドがなくても初期化成功
    return true;
}

//==== ゲームパッド検索 ====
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

//==== デバイス列挙 ====
BOOL CALLBACK GamePad::EnumGamePadCallBack(
    const DIDEVICEINSTANCE* instance,
    VOID* context
)
{
    GamePad* gamePad = static_cast<GamePad*>(context);

    IDirectInputDevice8* device = nullptr;

    // デバイス作成
    HRESULT hr = gamePad->m_pDirectInput->CreateDevice(
        instance->guidInstance,
        &device,
        nullptr
    );

    if (FAILED(hr))
        return DIENUM_CONTINUE;

    // データ形式設定
    hr = device->SetDataFormat(&c_dfDIJoystick2);

    if (FAILED(hr))
    {
        device->Release();
        return DIENUM_CONTINUE;
    }

    // 協調レベル設定
    hr = device->SetCooperativeLevel(
        gamePad->m_hWnd,
        DISCL_FOREGROUND | DISCL_NONEXCLUSIVE
    );

    if (FAILED(hr))
    {
        device->Release();
        return DIENUM_CONTINUE;
    }

    // デバイス保存
    gamePad->m_pDevice = device;

    // 入力取得開始
    // 失敗してもUpdate()で再取得を試みる
    gamePad->m_pDevice->Acquire();

    return DIENUM_STOP;
}

//==== 更新処理 ====
void GamePad::Update()
{
    // ゲームパッドが未接続の場合
    if (m_pDevice == nullptr)
    {
        ClearState();

        m_retryCount++;

        // 約30フレームごとに再検索
        if (m_retryCount >= 30)
        {
            m_retryCount = 0;
            FindDevice();
        }

        return;
    }

    // 前フレームの状態を保存
    m_oldState = m_state;

    // ゲームパッドの状態更新
    HRESULT hr = m_pDevice->Poll();

    // 更新に失敗した場合は再取得
    if (FAILED(hr))
    {
        hr = m_pDevice->Acquire();

        if (SUCCEEDED(hr))
        {
            hr = m_pDevice->Poll();
        }
    }

    // ゲームパッドが取り外された場合
    if (hr == DIERR_UNPLUGGED)
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;

        ClearState();
        return;
    }

    // まだ入力を取得できない場合
    if (FAILED(hr))
    {
        ClearState();
        return;
    }

    // 入力状態取得
    hr = m_pDevice->GetDeviceState(
        sizeof(DIJOYSTATE2),
        &m_state
    );

    // ゲームパッドが取り外された場合
    if (hr == DIERR_UNPLUGGED)
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;

        ClearState();
        return;
    }

    // 入力取得失敗
    if (FAILED(hr))
    {
        ClearState();
        return;
    }
}

//==== ボタンが押されているか ====
bool GamePad::IsPressed(int button) const
{
    if (m_pDevice == nullptr)
        return false;

    if (button < 0 || button >= 128)
        return false;

    return (m_state.rgbButtons[button] & 0x80) != 0;
}

//==== ボタンが押された瞬間か ====
bool GamePad::IsTrigger(int button) const
{
    if (m_pDevice == nullptr)
        return false;

    if (button < 0 || button >= 128)
        return false;

    return
        !(m_oldState.rgbButtons[button] & 0x80) &&
        (m_state.rgbButtons[button] & 0x80);
}

//==== ボタンが離された瞬間か ====
bool GamePad::IsRelease(int button) const
{
    if (m_pDevice == nullptr)
        return false;

    if (button < 0 || button >= 128)
        return false;

    return
        (m_oldState.rgbButtons[button] & 0x80) &&
        !(m_state.rgbButtons[button] & 0x80);
}

//==== 十字キーが押された瞬間か ====
bool GamePad::IsDPadTrigger(DPad direction) const
{
    if (m_pDevice == nullptr)
        return false;

    DWORD oldValue = m_oldState.rgdwPOV[0];
    DWORD currentValue = m_state.rgdwPOV[0];

    bool oldPressed = false;
    bool currentPressed = false;

    switch (direction)
    {
    case DPad_Up:

        oldPressed =
            oldValue == 0 ||
            oldValue == 4500 ||
            oldValue == 31500;

        currentPressed =
            currentValue == 0 ||
            currentValue == 4500 ||
            currentValue == 31500;

        break;

    case DPad_Down:

        oldPressed =
            oldValue == 18000 ||
            oldValue == 13500 ||
            oldValue == 22500;

        currentPressed =
            currentValue == 18000 ||
            currentValue == 13500 ||
            currentValue == 22500;

        break;

    case DPad_Left:

        oldPressed =
            oldValue == 27000 ||
            oldValue == 22500 ||
            oldValue == 31500;

        currentPressed =
            currentValue == 27000 ||
            currentValue == 22500 ||
            currentValue == 31500;

        break;

    case DPad_Right:

        oldPressed =
            oldValue == 9000 ||
            oldValue == 4500 ||
            oldValue == 13500;

        currentPressed =
            currentValue == 9000 ||
            currentValue == 4500 ||
            currentValue == 13500;

        break;

    default:
        return false;
    }

    return !oldPressed && currentPressed;
}

//==== 十字キーが押されているか ====
bool GamePad::IsDPadPressed(DPad direction) const
{
    if (!m_pDevice) return false;

    DWORD pov = m_state.rgdwPOV[0];

    // 十字キーが押されていない
    if (pov == 0xFFFFFFFF)
        return false;

    switch (direction)
    {
    case DPad_Up:
        return pov == 0 || pov == 4500 || pov == 31500;

    case DPad_Down:
        return pov == 18000 || pov == 13500 || pov == 22500;

    case DPad_Left:
        return pov == 27000 || pov == 22500 || pov == 31500;

    case DPad_Right:
        return pov == 9000 || pov == 4500 || pov == 13500;
    }

    return false;
}

//==== スティックのデッドゾーン処理 ====
void GamePad::ApplyDeadZone(LONG& x, LONG& y) const
{
    if (abs(x) < DEAD_ZONE)
        x = 0;

    if (abs(y) < DEAD_ZONE)
        y = 0;
}

//==== スティック入力取得 ====
void GamePad::GetStick(
    Stick stick,
    LONG& x,
    LONG& y
) const
{
    if (m_pDevice == nullptr)
    {
        x = 0;
        y = 0;
        return;
    }

    if (stick == Stick_Left)
    {
        // 左スティック
        x = m_state.lX - 32767;
        y = m_state.lY - 32767;
    }
    else if (stick == Stick_Right)
    {
        // 右スティック
        LONG rightX;
        LONG rightY;

        //if (m_state.lRx == 0)   R2
            rightX = m_state.lZ;
       // else
         //   rightX = m_state.lRx;

        //if (m_state.lRy == 0)
            rightY = m_state.lRz;
       // else
         //   rightY = m_state.lRy;

        x = rightX - 32767;
        y = rightY - 32767;
    }
    else
    {
        x = 0;
        y = 0;
        return;
    }

    // デッドゾーン処理
    ApplyDeadZone(x, y);
}

//==== 解放処理 ====
void GamePad::Release()
{
    // ゲームパッドのデバイス解放
    if (m_pDevice != nullptr)
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;
    }

    // DirectInput解放
    if (m_pDirectInput != nullptr)
    {
        m_pDirectInput->Release();
        m_pDirectInput = nullptr;
    }

    // ウィンドウハンドル初期化
    m_hWnd = nullptr;

    // 入力状態初期化
    ClearState();

    // 再接続カウンター初期化
    m_retryCount = 0;
}
