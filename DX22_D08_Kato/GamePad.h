
#pragma once

#include <Windows.h>
#include <dinput.h>

// DirectInputに必要なライブラリ
#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")

class GamePad {

public:

    // ボタン
    enum Button
    {
        Button_X = 0,  //□ボタン
        Button_A,      //×ボタン
        Button_B,      //〇ボタン
        Button_Y,      //△ボタン
        Button_LB,     //LBボタン
        Button_RB,     //RBボタン
        Button_LS,     //左スティック押し込み
        Button_RS,     //右スティック押し込み
        Button_Back,   //Backボタン
        Button_Start   //Startボタン
    };

    // 十字キーの方向
    enum DPad
    {
        DPad_Up,    //上
        DPad_Down,  //下
        DPad_Left,  //左
        DPad_Right  //右
    };

    // スティックの種類
    enum Stick
    {
        Stick_Left,  //左スティック
        Stick_Right  //右スティック
    };

private:

    // 基本処理
    GamePad();
    ~GamePad();

    // コピー禁止
    GamePad(const GamePad&) = delete;
    GamePad& operator=(const GamePad&) = delete;

    // DirectInput
    IDirectInput8* m_pDirectInput;   //DirectInput
    IDirectInputDevice8* m_pDevice;  //ゲームパッドの情報

    // ウィンドウハンドル
    HWND m_hWnd;

    // 現在と前フレームの入力状態
    DIJOYSTATE2 m_state;
    DIJOYSTATE2 m_oldState;

    // 再接続確認用
    int m_retryCount;

    // デッドゾーン
    static constexpr LONG DEAD_ZONE = 5000;

    // デバイス列挙コールバック
    static BOOL CALLBACK EnumGamePadCallBack(
        const DIDEVICEINSTANCE* instance,
        VOID* context
    );

    // ゲームパッド検索
    bool FindDevice();

    // スティックのデッドゾーン処理
    void ApplyDeadZone(LONG& x, LONG& y) const;

    // 入力状態を初期化
    void ClearState();

public:

    // シングルトンインスタンス取得
    static GamePad& GetInstance();

    // 初期化処理
    bool Initialize(HINSTANCE hInstance, HWND hWnd);

    // 更新処理
    void Update();

    // 解放
    void Release();

    // ボタン判定
    bool IsPressed(int button) const;
    bool IsTrigger(int button) const;
    bool IsRelease(int button) const;

    // 十字キー判定
    bool IsDPadTrigger(DPad direction) const;
    bool IsDPadPressed(DPad direction) const;

    // スティック入力状態取得
    void GetStick(Stick stick, LONG& x, LONG& y) const;
};
