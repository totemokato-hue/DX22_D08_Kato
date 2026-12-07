#pragma once
#include <Windows.h>
#include <dinput.h>

//DirectInputに必要なライブラリをリンク
#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")

class GamePad {

public:

	enum Button {
		Button_X = 0,  //Xボタン
		Button_A,      //Aボタン
		Button_B,      //Bボタン
		Button_Y,      //Yボタン
		Button_LB,     //LBボタン
		Button_RB,     //RBボタン
		Button_LS,     //ZL
		Button_RS,     //ZR
		Button_Back,   //Backボタン
		Button_Start,  //Startボタン

	};

private:
	IDirectInput8* m_pDirectInput;  //DirectInputの管理
	IDirectInputDevice8* m_pDevice;  //ゲームパッドの情報

	HWND m_hWnd;  

	DIJOYSTATE2 m_state;  //ゲームパッドの入力状態
	DIJOYSTATE2 m_oldState;  //前フレームのゲームパッドの入力状態

	static BOOL CALLBACK EnumGamePadCallBack(const DIDEVICEINSTANCE *instance, VOID *context);

	// デッドゾーン関連
	static constexpr LONG DEAD_ZONE = 5000;

	// デッドゾーン処理
	void ApplyDeadZone(LONG& x, LONG& y) const;
public:
	
	GamePad();
	~GamePad();

	//初期化処理
	bool Initialize(HINSTANCE hInstance, HWND hWnd);
	
	//更新処理
	void Update();

	//解放処理
	void Release();

	//指定したボタンが押されているか
	bool IsPressed(int button) const;

	//指定したボタンが押された瞬間か
	bool IsTrigger(int button) const;

	//指定したボタンが離された瞬間か
	bool IsRelease(int button) const;

	//左スティックのX軸の入力値を取得
	LONG GetLeftStickX() const;

	//左スティックのY軸の入力値を取得
	LONG GetLeftStickY() const;

	//右スティックのX軸の入力値を取得
	LONG GetRightStickX() const;

	//右スティックのY軸の入力値を取得
	LONG GetRightStickY() const;
};