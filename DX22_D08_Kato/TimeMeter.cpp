/**
* @file		TimeMeter.cpp
* @brief	タイムメーターの実装
* @author	伊奈　拓杜
* @date		2026/12/07 (月)
*
* @details	・
*
* @note		・
*
* @par		2026/12/07 (月) [伊奈]
*			・基本的な実装
*/

//＝＝＝インクルード＝＝＝
#include "TimeMeter.h"

// コンストラクタ
TimeMeter::TimeMeter()
{
    m_pTexture = nullptr;

    // ゲージの描画座標
    m_pos = { 640.0f, 600.0f };

    // ゲージのサイズ
    m_size = { 500.0f, 30.0f };

    // キャラクターの描画サイズ
    m_enemySize = { 50.0f, 60.0f };
    m_citizenSize = { 40.0f, 50.0f };

    // 白色テクスチャの生成
    m_pTexture = new Texture();

    const unsigned int white = 0xFFFFFFFF;

    // 白色テクスチャの作成
    HRESULT hr = m_pTexture->Create(
        DXGI_FORMAT_R8G8B8A8_UNORM,
        1,
        1,
        &white
    );

    // テクスチャ生成失敗
    if (FAILED(hr))
    {
        delete m_pTexture;
        m_pTexture = nullptr;

        MessageBox(
            NULL,
            "タイムメーターのテクスチャ生成に失敗しました",
            "エラー",
            MB_OK | MB_ICONERROR
        );
    }

    Init(30.0f);
}

// デストラクタ
TimeMeter::~TimeMeter()
{
}

// 初期化
void TimeMeter::Init(float maxTime)
{
    m_maxTime = maxTime > 0.0f ? maxTime : 1.0f;

    Reset();
}

// 更新処理
void TimeMeter::Update(float deltaTime)
{
    switch (m_state)
    {
    case State::Wait:
        break;

    case State::Count:

        // 経過時間を加算
        m_time += deltaTime;

        // 制限時間に到達した場合
        if (m_time >= m_maxTime)
        {
            m_time = m_maxTime;
            m_state = State::Attack;
            m_animTime = 0.0f;
        }

        // ゲージの進行割合を計算
        m_ratio = m_time / m_maxTime;

        break;

    case State::Attack:

        // 攻撃アニメーションの時間を加算
        m_animTime += deltaTime;

        // 攻撃演出終了
        if (m_animTime >= 1.0f)
        {
            m_state = State::FadeOut;
            m_animTime = 0.0f;
        }

        break;

    case State::FadeOut:

        // 不透明度を減少させる
        m_alpha -= deltaTime;

        // フェードアウト終了
        if (m_alpha <= 0.0f)
        {
            m_alpha = 0.0f;
            m_state = State::End;
        }

        break;

    case State::End:
        break;
    }
}

// 描画処理
void TimeMeter::Draw()
{
    // 描画終了・テクスチャ確認
    if (m_state == State::End || !m_pTexture)
        return;

    //==================================================
    // 行列設定
    //==================================================

    // ワールド行列
    DirectX::XMMATRIX world =
        DirectX::XMMatrixIdentity();

    // ビュー行列
    DirectX::XMMATRIX view =
        DirectX::XMMatrixIdentity();

    // 射影行列
    DirectX::XMMATRIX projection =
        DirectX::XMMatrixOrthographicOffCenterLH(
            0.0f, 1280.0f,
            0.0f, 720.0f,
            0.0f, 1.0f
        );

    // 行列を格納するための変数
    DirectX::XMFLOAT4X4 matWorld;
    DirectX::XMFLOAT4X4 matView;
    DirectX::XMFLOAT4X4 matProjection;

    // 行列を格納
    DirectX::XMStoreFloat4x4(
        &matWorld,
        DirectX::XMMatrixTranspose(world)
    );

    DirectX::XMStoreFloat4x4(
        &matView,
        DirectX::XMMatrixTranspose(view)
    );

    DirectX::XMStoreFloat4x4(
        &matProjection,
        DirectX::XMMatrixTranspose(projection)
    );

    // Spriteに設定
    Sprite::SetWorld(matWorld);
    Sprite::SetView(matView);
    Sprite::SetProjection(matProjection);

    //==================================================
    // 共通設定
    //==================================================

    // デフォルトシェーダーを使用
    Sprite::SetVertexShader(nullptr);
    Sprite::SetPixelShader(nullptr);

    // 白色テクスチャを設定
    Sprite::SetTexture(m_pTexture);

    // UV座標設定
    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });

    //==================================================
    // 青色ゲージ
    //==================================================

    Sprite::SetOffset(m_pos);
    Sprite::SetSize(m_size);
    Sprite::SetColor({ 0.0f, 0.6f, 1.0f, m_alpha });
    Sprite::Draw();

    //==================================================
    // 赤色ゲージ
    //==================================================

    if (m_ratio > 0.0f)
    {
        // 赤色ゲージの横幅
        float redWidth = m_size.x * m_ratio;

        // ゲージの左端座標
        float leftX = m_pos.x - m_size.x * 0.5f;

        // 赤色ゲージの中心座標
        float redX = leftX + redWidth * 0.5f;

        // 赤色ゲージの描画
        Sprite::SetOffset({ redX, m_pos.y });
        Sprite::SetSize({ redWidth, m_size.y });
        Sprite::SetColor({ 1.0f, 0.0f, 0.0f, m_alpha });
        Sprite::Draw();
    }

    //==================================================
    // キャラクターの描画
    //==================================================

    // 市民の描画
    DrawCitizen();

    // 敵の描画
    DrawEnemy();

    //==================================================
    // 描画設定のリセット
    //==================================================

    // 描画色を白色に戻す
    Sprite::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
}

// 敵の表示
void TimeMeter::DrawEnemy()
{
    // ゲージの左端座標
    float leftX = m_pos.x - m_size.x * 0.5f;

    // 時間経過に応じた敵のX座標
    float enemyX = leftX + m_size.x * m_ratio;

    // ゲージの上に乗るようにY座標を計算
    float enemyY = m_pos.y
        + m_size.y * 0.5f
        + m_enemySize.y * 0.5f;

    // テクスチャ設定
    Sprite::SetTexture(m_pTexture);

    // 座標設定
    Sprite::SetOffset({ enemyX, enemyY });

    // サイズ設定
    Sprite::SetSize(m_enemySize);

    // 仮の敵の色（黄色）
    Sprite::SetColor({ 1.0f, 0.8f, 0.0f, m_alpha });

    // 描画
    Sprite::Draw();
}

// 市民の表示
void TimeMeter::DrawCitizen()
{
    // ゲージの右端座標
    float citizenX = m_pos.x + m_size.x * 0.5f;

    // ゲージの上に乗るようにY座標を計算
    float citizenY = m_pos.y
        + m_size.y * 0.5f
        + m_citizenSize.y * 0.5f;

    // テクスチャ設定
    Sprite::SetTexture(m_pTexture);

    // 座標設定
    Sprite::SetOffset({ citizenX, citizenY });

    // サイズ設定
    Sprite::SetSize(m_citizenSize);

    // 仮の市民の色（水色）
    Sprite::SetColor({ 0.2f, 0.8f, 1.0f, m_alpha });

    // 描画
    Sprite::Draw();
}

// 時間計測開始
void TimeMeter::Start()
{
    if (m_state == State::Wait)
        m_state = State::Count;
}

// リセット
void TimeMeter::Reset()
{
    m_state = State::Wait;
    m_time = 0.0f;
    m_animTime = 0.0f;
    m_ratio = 0.0f;
    m_alpha = 1.0f;
}

// 制限時間到達判定
bool TimeMeter::IsTimeUp() const
{
    return m_time >= m_maxTime;
}

// 演出終了判定
bool TimeMeter::IsEnd() const
{
    return m_state == State::End;
}

// テクスチャ設定
void TimeMeter::SetTexture(Texture* tex)
{
    m_pTexture = tex;
}

// ゲージの進行割合を取得
float TimeMeter::GetRatio() const
{
    return m_ratio;
}

// 残り時間を取得
float TimeMeter::GetRemainingTime() const
{
    return m_maxTime - m_time;
}