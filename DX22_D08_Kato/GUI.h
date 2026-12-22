/**
* @file     GUI.h
* @brief    GUIの基本機能
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "Texture.h"
#include "Font.h"
#include <DirectXMath.h>
#include <string>

//＝＝＝構造体＝＝＝
struct GUIRect
{
    float x;
    float y;
    float width;
    float height;
};

//＝＝＝クラス宣言＝＝＝
class GUI
{
public:
    GUI();
    ~GUI();

    // 初期化
    bool Init();

    // マウス更新
    void Update();

    // GUI描画開始・終了
    void BeginDraw();
    void EndDraw();

    // 四角形描画
    void DrawRect(
        const GUIRect& rect,
        const DirectX::XMFLOAT4& color
    );

    // ボタン描画
    void DrawButton(
        const GUIRect& rect,
        bool selected = false
    );

    // 文字付きボタン描画
    void DrawButton(
        const GUIRect& rect,
        const wchar_t* text,
        bool selected = false
    );

    // 文字描画
    void DrawText(
        const std::wstring& text,
        float x,
        float y,
        const DirectX::XMFLOAT4& color =
        { 1.0f, 1.0f, 1.0f, 1.0f }
    );

    // 中央揃え文字描画
    void DrawTextCenter(
        const std::wstring& text,
        const GUIRect& rect,
        const DirectX::XMFLOAT4& color =
        { 1.0f, 1.0f, 1.0f, 1.0f }
    );

    // マウスが範囲内にあるか
    bool IsHover(const GUIRect& rect) const;

    // ボタンがクリックされたか
    bool IsClicked(const GUIRect& rect) const;

    // マウス座標取得
    DirectX::XMFLOAT2 GetMousePos() const
    {
        return m_mousePos;
    }

    // 左クリック中か
    bool IsMouseDown() const
    {
        return m_mouseDown;
    }

    // 左クリックした瞬間か
    bool IsMouseTrigger() const
    {
        return m_mouseTrigger;
    }

private:
    // テクスチャ描画
    void DrawTexture(
        Texture* texture,
        const GUIRect& rect,
        const DirectX::XMFLOAT4& color
    );

    // 白色テクスチャ
    Texture* m_pWhiteTexture;

    // フォント
    Font m_font;

    // アルファブレンド
    ID3D11BlendState* m_pBlendState;

    // 描画前のブレンドステート
    ID3D11BlendState* m_pOldBlendState;
    float m_oldBlendFactor[4];
    UINT m_oldSampleMask;

    // マウス座標
    DirectX::XMFLOAT2 m_mousePos;

    // マウス状態
    bool m_mouseDown;
    bool m_oldMouseDown;
    bool m_mouseTrigger;
    bool m_mouseValid;
};