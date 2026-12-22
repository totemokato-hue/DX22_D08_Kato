/**
* @file     Font.h
* @brief    文字テクスチャの生成・管理
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include "Texture.h"
#include <string>
#include <map>
#include <memory>

//＝＝＝クラス宣言＝＝＝
class Font
{
public:
    Font();
    ~Font();

    // 初期化
    bool Init(int fontSize = 18);

    // 終了処理
    void Uninit();

    // 文字テクスチャ取得
    Texture* GetTexture(const std::wstring& text);

private:
    // 文字テクスチャ生成
    std::unique_ptr<Texture> CreateTexture(
        const std::wstring& text
    );

    // GDI描画用デバイスコンテキスト
    HDC m_hDC;

    // フォント
    HFONT m_hFont;
    HGDIOBJ m_hOldFont;

    // 生成済み文字テクスチャ
    std::map<
        std::wstring,
        std::unique_ptr<Texture>
    > m_cache;
};