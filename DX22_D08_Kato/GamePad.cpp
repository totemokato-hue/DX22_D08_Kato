#include "GamePad.h"
#include <cmath>

//コンストラクタ
GamePad::GamePad()
	: m_pDirectInput(nullptr)
	, m_pDevice(nullptr)
	, m_hWnd(nullptr)
	, m_state{}
	, m_oldState{}
{
}

//デストラクタ
GamePad::~GamePad()
{
    Release();
}

//初期化処理
bool GamePad::Initialize(HINSTANCE hInstance, HWND hWnd)
{
	//ウィンドウハンドルを保存
    m_hWnd = hWnd;

    //DirectInputの初期化
   HRESULT hr = DirectInput8Create(
	   hInstance,                //アプリケーションのインスタンスハンドル
	   DIRECTINPUT_VERSION,      //DirectInputのバージョン
	   IID_IDirectInput8,        //DirectInput8のインターフェースID
	   (void**)&m_pDirectInput,  //DirectInput8のインターフェースポインタ
	   nullptr                   //COMの所有権を持たない
    );

   if (FAILED(hr)) {

       return false;
   }

   //接続されているゲームパッドの列挙
   hr = m_pDirectInput->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumGamePadCallBack, this, DIEDFL_ATTACHEDONLY);

   //ゲームパッドが見つからなかった場合は初期化失敗
   if (FAILED(hr) || !m_pDevice) {

        Release();
        return false;
   }

    return true;
}

//ゲームパッドの列挙コールバック関数
BOOL CALLBACK GamePad::EnumGamePadCallBack(const DIDEVICEINSTANCE *instance, VOID *context)
{
	//GamePadクラスのインスタンスを取得
   GamePad* gamePad = static_cast<GamePad*>(context);

   //ゲームパッドのデバイスを作成するためのポインタ
   IDirectInputDevice8* device = nullptr;

   //列挙されたゲームパッドのデバイスを作成
   HRESULT hr = gamePad->m_pDirectInput->CreateDevice(instance->guidInstance, &device, nullptr);

   //デバイスの作成に失敗した場合は次のゲームパッドを列挙
   if (FAILED(hr)) {

       return DIENUM_CONTINUE;
   }

   //入力データの形式を設定
   //DIJOYSTATE2形式で入力情報を取得できるようにする
   hr = device->SetDataFormat(&c_dfDIJoystick2);

   //入力データの形式の設定に失敗した場合は次のゲームパッドを列挙
   if (FAILED(hr)) {

       device->Release();
       return DIENUM_CONTINUE;
   }

   //DirectInputの協調レベルを設定
   hr = device->SetCooperativeLevel(gamePad->m_hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);

   //協調レベルの設定に失敗した場合は次のゲームパッドを列挙
   if (FAILED(hr)) {

       device->Release();
       return DIENUM_CONTINUE;
   }

   //使用するゲームパッドを保存
   gamePad->m_pDevice = device;

   //ゲームパッドの入力取得開始
   gamePad->m_pDevice->Acquire();

   //最初に取得できたゲームパッドを使用
   //これ以上の列挙を行わない
   return DIENUM_STOP;
}

//更新処理
void GamePad::Update()
{
    //ゲームパッドが存在しない場合は何もしない
    if (!m_pDevice) {

        return;
    }

	m_oldState = m_state;  //前フレームの入力状態を保存

    //ゲームパッドの状態を更新  
    HRESULT hr = m_pDevice->Poll();

	//更新に失敗した場合は再取得を試みる
    if (FAILED(hr)) {

		//ゲームパッドの取得を試みる
        hr = m_pDevice->Acquire();

		//再取得に失敗した場合は更新を諦める
        if (FAILED(hr)) {

            return;
        }

        //再取得後にもう一度更新
        hr = m_pDevice->Poll();

		//更新に失敗した場合は更新を諦める
        if (FAILED(hr)) {

            return;
        }
    }

    //入力データを取得
    hr = m_pDevice->GetDeviceState(sizeof(DIJOYSTATE2), &m_state);

	//入力データの取得に失敗した場合は入力状態を初期化
    if (FAILED(hr)) {
    
        ZeroMemory(&m_state, sizeof(m_state));
    }
}

//指定したボタンが押されているか
bool GamePad::IsPressed(int button) const
{
    //ボタン番号が範囲外の場合は押されていないとみなす
    if (button < 0 || button >= 128)
        return false;

    //ボタンの状態を判定
    return       (m_oldState.rgbButtons[button] & 0x80) && (m_state.rgbButtons[button] & 0x80);
}

//指定したボタンが押された瞬間か
bool GamePad::IsTrigger(int button) const
{

	//ボタン番号が範囲外の場合は押されていないとみなす
    if (button < 0 || button >= 128)
        return false;
    
	//ボタンの状態を判定
	return       !(m_oldState.rgbButtons[button] & 0x80) && (m_state.rgbButtons[button] & 0x80);
}

//指定したボタンが離された瞬間か
bool GamePad::IsRelease(int button) const
{
	//ボタン番号が範囲外の場合は押されていないとみなす
    if (button < 0 || button >= 128)
		return false;

	//ボタンの状態を判定
	return    (m_oldState.rgbButtons[button] & 0x80) && !(m_state.rgbButtons[button] & 0x80);
}

/**
* @brief    左スティックのX軸の入力値を取得
* @return   LONG デッドゾーン処理後のX軸入力値
*/
LONG GamePad::GetLeftStickX() const
{
    // ゲームパッド未接続時
    if (!m_pDevice)
        return 0;

    // 入力値の中心を0にする
    LONG x = m_state.lX - 32767;
    LONG y = m_state.lY - 32767;

    // デッドゾーン処理
    ApplyDeadZone(x, y);

    return x;
}

/**
* @brief    左スティックのY軸の入力値を取得
* @return   LONG デッドゾーン処理後のY軸入力値
*/
LONG GamePad::GetLeftStickY() const
{
    // ゲームパッド未接続時
    if (!m_pDevice)
        return 0;

    // 入力値の中心を0にする
    LONG x = m_state.lX - 32767;
    LONG y = m_state.lY - 32767;

    // デッドゾーン処理
    ApplyDeadZone(x, y);

    return y;
}

/**
* @brief    右スティックのX軸の入力値を取得
* @return   LONG デッドゾーン処理後のX軸入力値
*/
LONG GamePad::GetRightStickX() const
{
    if (!m_pDevice)
        return 0;

    LONG x = 0;
    LONG y = 0;

    // 右スティックの入力値を取得
    if (m_state.lRx == 0)
    {
        x = m_state.lZ - 32767;
    }

    if (m_state.lRy == 0)
    {
        y = m_state.lRz - 32767;
    }

    // デッドゾーン処理
    ApplyDeadZone(x, y);

    return x;
}

/**
* @brief    右スティックのY軸の入力値を取得
* @return   LONG デッドゾーン処理後のY軸入力値
*/
LONG GamePad::GetRightStickY() const
{
    if (!m_pDevice)
        return 0;

    LONG x = 0;
    LONG y = 0;

    // 右スティックの入力値を取得
    if (m_state.lRx == 0)
    {
        x = m_state.lZ - 32767;
    }

    if (m_state.lRy == 0)
    {
        y = m_state.lRz - 32767;
    }

    // デッドゾーン処理
    ApplyDeadZone(x, y);

    return y;
}

//解放処理
void GamePad::Release()
{
	//ゲームパッドのデバイスを解放
    if (m_pDevice)
    {
        m_pDevice->Unacquire();
        m_pDevice->Release();
        m_pDevice = nullptr;
	}

	//DirectInputの解放
    if (m_pDirectInput)
    {
        m_pDirectInput->Release();
        m_pDirectInput = nullptr;
    }

	//ウィンドウハンドルを初期化 
    m_hWnd = nullptr;
        
	//入力状態を初期化
    ZeroMemory(&m_state, sizeof(m_state));
}

/**
* @brief    スティックのデッドゾーン処理
* @param    x X軸の入力値
* @param    y Y軸の入力値
*/
void GamePad::ApplyDeadZone(LONG& x, LONG& y) const
{
    // スティックの入力の大きさを計算
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);

    float length = std::sqrt(fx * fx + fy * fy);

    // デッドゾーン内なら入力を無効化
    if (length <= DEAD_ZONE)
    {
        x = 0;
        y = 0;
    }
}