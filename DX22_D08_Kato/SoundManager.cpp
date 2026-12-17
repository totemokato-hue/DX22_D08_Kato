#include "SoundManager.h"
#include <cstdlib>
#include <cstdio>

//==== 内部用：メモリ確保・解放・エラー関数 ==== 
namespace
{
    void* UserAlloc(void* obj, CriUint32 size)
    {
        return std::malloc(size);
    }

    void UserFree(void* obj, void* ptr)
    {
        std::free(ptr);
    }

    void UserErrorCallback(const CriChar8* errid, CriUint32 p1, CriUint32 p2, CriUint32* parray)
    {
        const CriChar8* errmsg = criErr_ConvertIdToMessage(errid, p1, p2);
        std::printf("%s\n", errmsg);
    }
}

//==== プレーヤー生成用ヘルパー関数 ====
CriAtomExPlayerHn SoundManager::CreatePlayer(bool attach_fader)
{
    CriAtomExPlayerHn player = criAtomExPlayer_Create(NULL, NULL, 0);
    if (player)
    {
        if (attach_fader)
        {
            criAtomExPlayer_AttachFader(player, NULL, NULL, 0);
        }
        m_players.push_back(player);
    }
    return player;
}

//==== 初期化処理(acfファイルのパス) ====
void SoundManager::Initialize(const char* acf_path)
{
    /* エラーコールバック関数の登録 */
    criErr_SetCallback(UserErrorCallback);
    /* メモリアロケーターの登録 */
    criAtomEx_SetUserAllocator(UserAlloc, UserFree, NULL);
    /* ライブラリの初期化 */
    criAtomEx_Initialize_WASAPI(NULL, NULL, 0);

    /* ACFの読み込み */
    if (acf_path)
    {
        criAtomEx_RegisterAcfFile(NULL, acf_path, NULL, 0);
    }

    /* D-BAS(ストリーミング再生用)の作成 */
    m_dbas_id = criAtomExDbas_Create(NULL, NULL, 0);

    /* ボイスプールの作成 */
    CriAtomExStandardVoicePoolConfig vp_config;
    criAtomExVoicePool_SetDefaultConfigForStandardVoicePool(&vp_config);
    vp_config.num_voices = 16;                          // 同時発音数
    vp_config.player_config.streaming_flag = CRI_TRUE;  // ストリーミング再生を有効化
    m_voice_pool = criAtomExVoicePool_AllocateStandardVoicePool(&vp_config, NULL, 0);

    /* プレーヤーの作成 */
    m_se_player = CreatePlayer(false);   // SE用（フェーダーなし）
    m_bgm_player = CreatePlayer(true);    // BGM用（フェーダーあり）
}

//==== 毎フレーム更新処理 ====
void SoundManager::Update()
{
    /* CRI ADXの内部状態を更新（毎フレーム必須）*/
    criAtomEx_ExecuteMain();
}

//==== 終了処理 ====
void SoundManager::Finalize()
{
    /* 全プレーヤーの解放 */
    for (auto player : m_players)
    {
        if (player) criAtomExPlayer_Destroy(player);
    }
    m_players.clear();
    m_se_player = nullptr;
    m_bgm_player = nullptr;

    /* 全ACB（＋AWB）の解放 */
    UnloadAllAcb();

    /* ACFの解放 */
    criAtomEx_UnregisterAcf();

    /* ボイスプールの解放 */
    if (m_voice_pool)
    {
        criAtomExVoicePool_Free(m_voice_pool);
        m_voice_pool = nullptr;
    }

    /* D-BASの解放 */
    if (m_dbas_id != CRIATOMDBAS_ILLEGAL_ID)
    {
        criAtomExDbas_Destroy(m_dbas_id);
        m_dbas_id = CRIATOMDBAS_ILLEGAL_ID;
    }

    /* ライブラリの終了 */
    criAtomEx_Finalize_WASAPI();
}

//==== キー名の設定 ACB + AWBファイルの読み込み(キー名, acpのパス, awbのパス) ====
bool SoundManager::LoadAcb(const std::string& key, const char* acb_path, const char* awb_path)
{
    if (!acb_path) return false;

    /* すでに同じキーで読み込み済みなら何もしない */
    if (m_acb_map.find(key) != m_acb_map.end())
    {
        return true;
    }

    CriAtomExAcbHn acb_hn = criAtomExAcb_LoadAcbFile(NULL, acb_path, NULL, awb_path, NULL, 0);
    if (acb_hn == nullptr)
    {
        return false;   // 読み込み失敗
    }

    m_acb_map[key] = acb_hn;
    return true;
}

//==== 指定したACBファイルの解放(キー名) ====
void SoundManager::UnloadAcb(const std::string& key)
{
    auto it = m_acb_map.find(key);
    if (it != m_acb_map.end())
    {
        if (it->second)
        {
            criAtomExAcb_Release(it->second);
        }
        m_acb_map.erase(it);
    }
}

//==== 全ACBファイルの解放 ====
void SoundManager::UnloadAllAcb()
{
    for (auto& pair : m_acb_map)
    {
        if (pair.second)
        {
            criAtomExAcb_Release(pair.second);
        }
    }
    m_acb_map.clear();
}

//==== SEの再生(キー名, キュー名) ====
CriAtomExPlaybackId SoundManager::PlaySE(const std::string& acb_key, const char* cue_name)
{
    auto it = m_acb_map.find(acb_key);
    if (!m_se_player || it == m_acb_map.end() || !it->second)
    {
        return CRIATOMEX_INVALID_PLAYBACK_ID;
    }

    /* プレーヤーに音声データをセット */
    criAtomExPlayer_SetCueName(m_se_player, it->second, cue_name);

    /* 再生IDを返す */
    return criAtomExPlayer_Start(m_se_player);
}

//==== SEの再生(キー名, キューID) キューIDが0だとオーバーロード ====
CriAtomExPlaybackId SoundManager::PlaySE(const std::string& acb_key, CriAtomExCueId cue_id)
{
    auto it = m_acb_map.find(acb_key);
    if (!m_se_player || it == m_acb_map.end() || !it->second)
    {
        return CRIATOMEX_INVALID_PLAYBACK_ID;
    }

    criAtomExPlayer_SetCueId(m_se_player, it->second, cue_id);
    return criAtomExPlayer_Start(m_se_player);
}

//==== Press → Hold → Release SEの再生　キュー名 ====
SoundManager::PressHoldSEState SoundManager::StartPressHoldSE(const std::string& acb_key, const char* press_cue_name, const char* hold_cue_name, const char* release_cue_name)
{
    PressHoldSEState state;

    if (!press_cue_name || !hold_cue_name || !release_cue_name)
        return state;

    state.acb_key = acb_key;
    state.press_cue_name = press_cue_name;
    state.hold_cue_name = hold_cue_name;
    state.release_cue_name = release_cue_name;

    state.use_cue_id = false;
    
    state.press_length_ms = GetCueLength(acb_key, press_cue_name);

    state.press_playback_id = PlaySE(acb_key, press_cue_name);

    if (state.press_playback_id == CRIATOMEX_INVALID_PLAYBACK_ID)
        return state;

    state.active = true;

    return state;
}

//==== Press → Hold → Release SEの再生　キューID ====
SoundManager::PressHoldSEState SoundManager::StartPressHoldSE(const std::string& acb_key, CriAtomExCueId press_cue_id, CriAtomExCueId hold_cue_id, CriAtomExCueId release_cue_id)
{
    PressHoldSEState state;

    state.acb_key = acb_key;
    state.press_cue_id = press_cue_id;
    state.hold_cue_id = hold_cue_id;
    state.release_cue_id = release_cue_id;

    state.use_cue_id = true;

    // Pressの長さを自動取得
    state.press_length_ms = GetCueLength(acb_key, press_cue_id);

    // Press再生
    state.press_playback_id = PlaySE(acb_key, press_cue_id);

    if (state.press_playback_id == CRIATOMEX_INVALID_PLAYBACK_ID)
        return state;

    state.active = true;

    return state;
}

//==== Press → Hold → Release SEの再生 更新処理 ====
void SoundManager::UpdatePressHoldSE(PressHoldSEState& state, float delta_time, float lead_time_ms)
{
    if (!state.active || state.hold_started)
        return;

    // 経過時間をミリ秒に変換
    state.elapsed_time_ms += delta_time * 1000.0f;

    // Pressの長さが取得できない場合は従来の判定を使用
    if (state.press_length_ms < 0)
    {
        if (IsPlaying(state.press_playback_id))
            return;
    }
    else
    {
        // Press終了の少し前にHoldへ切り替える
        float switch_time =
            static_cast<float>(state.press_length_ms) - lead_time_ms;

        if (state.elapsed_time_ms < switch_time)
            return;
    }

    // Hold開始
    if (state.use_cue_id)
    {
        state.hold_playback_id =
            PlaySE(state.acb_key, state.hold_cue_id);
    }
    else
    {
        state.hold_playback_id =
            PlaySE(state.acb_key, state.hold_cue_name.c_str());
    }

    if (state.hold_playback_id != CRIATOMEX_INVALID_PLAYBACK_ID)
    {
        state.hold_started = true;
    }
}
//==== Hold停止・Release再生 ====
void SoundManager::StopPressHoldSE(PressHoldSEState& state)
{
    if (!state.active)
        return;

    // Pressがまだ鳴っていれば停止
    if (IsPlaying(state.press_playback_id))
    {
        StopSpecificSound(state.press_playback_id);
    }

    // Holdが鳴っていれば停止
    if (IsPlaying(state.hold_playback_id))
    {
        StopSpecificSound(state.hold_playback_id);
    }

    // Releaseを再生
    if (state.use_cue_id)
    {
        PlaySE(state.acb_key, state.release_cue_id);
    }
    else
    {
        PlaySE(state.acb_key, state.release_cue_name.c_str());
    }

    state.active = false;
}

//==== BGMの再生(キー名, キュー名, フェードイン時間, フェードアウト時間) ====
CriAtomExPlaybackId SoundManager::PlayBGM(const std::string& acb_key, const char* cue_name, CriSint32 fade_in_ms, CriSint32 fade_out_ms)
{
    auto it = m_acb_map.find(acb_key);
    if (!m_bgm_player || it == m_acb_map.end() || !it->second)
    {
        return CRIATOMEX_INVALID_PLAYBACK_ID;
    }

    /* フェードイン時間を設定 */
    criAtomExPlayer_SetFadeInTime(m_bgm_player, fade_in_ms);
    /* フェードアウト時間を設定（前回のBGMが鳴っていれば、自動でフェードアウトして切り替わる）*/
    criAtomExPlayer_SetFadeOutTime(m_bgm_player, fade_out_ms);

    criAtomExPlayer_SetCueName(m_bgm_player, it->second, cue_name);
    return criAtomExPlayer_Start(m_bgm_player);
}

//==== BGMの再生(キー名, キューID, フェードイン時間, フェードアウト時間) キューIDが0だとオーバーロード ====
CriAtomExPlaybackId SoundManager::PlayBGM(const std::string& acb_key, CriAtomExCueId cue_id, CriSint32 fade_in_ms, CriSint32 fade_out_ms)
{
    auto it = m_acb_map.find(acb_key);
    if (!m_bgm_player || it == m_acb_map.end() || !it->second)
    {
        return CRIATOMEX_INVALID_PLAYBACK_ID;
    }

    criAtomExPlayer_SetFadeInTime(m_bgm_player, fade_in_ms);
    criAtomExPlayer_SetFadeOutTime(m_bgm_player, fade_out_ms);

    criAtomExPlayer_SetCueId(m_bgm_player, it->second, cue_id);
    return criAtomExPlayer_Start(m_bgm_player);
}

//==== 特定の音を停止(キューID) ====
void SoundManager::StopSpecificSound(CriAtomExPlaybackId playback_id)
{
    /* 無効なIDでなければ停止を実行 */
    if (playback_id != CRIATOMEX_INVALID_PLAYBACK_ID)
    {
        criAtomExPlayback_Stop(playback_id);
    }
}

//==== 全てのSEを停止 ====
void SoundManager::StopSE()
{
    if (m_se_player)
    {
        criAtomExPlayer_Stop(m_se_player);
    }
}

//==== 全てのBGMを停止(フェードアウト時間) ====
void SoundManager::StopBGM(CriSint32 fade_out_ms)
{
    if (m_bgm_player)
    {
        criAtomExPlayer_SetFadeOutTime(m_bgm_player, fade_out_ms);
        criAtomExPlayer_Stop(m_bgm_player);
    }
}

//==== 特定の音(キューID)が現在再生中か判定 ====
bool SoundManager::IsPlaying(CriAtomExPlaybackId playback_id) const
{
    if (playback_id == CRIATOMEX_INVALID_PLAYBACK_ID)
    {
        return false;
    }

    CriAtomExPlaybackStatus status = criAtomExPlayback_GetStatus(playback_id);

    /* "再生準備中"または"再生中"なら true を返す */
    return (status == CRIATOMEXPLAYBACK_STATUS_PREP || status == CRIATOMEXPLAYBACK_STATUS_PLAYING);
}

//==== キューIDから再生時間を取得 ====
CriSint64 SoundManager::GetCueLength(const std::string& acb_key, CriAtomExCueId cue_id) const
{
    auto it = m_acb_map.find(acb_key);

    if (it == m_acb_map.end() || !it->second)
        return -1;

    return criAtomExAcb_GetLengthById(it->second, cue_id);
}

//==== キュー名から再生時間を取得 ====
CriSint64 SoundManager::GetCueLength(const std::string& acb_key, const char* cue_name) const
{
    if (!cue_name)
        return -1;

    auto it = m_acb_map.find(acb_key);

    if (it == m_acb_map.end() || !it->second)
        return -1;

    return criAtomExAcb_GetLengthByName(it->second, cue_name);
}

//==== カテゴリごとの音量を設定(カテゴリ名, 音量0.0f～1.0f) ====
void SoundManager::SetCategoryVolume(const char* category_name, float volume)
{
    if (!category_name) return;

    /* 0.0f ～ 1.0fの範囲に収める */
    float clamped_vol = (volume < 0.0f) ? 0.0f : (volume > 1.0f ? 1.0f : volume);

    /* カテゴリを指定して音量を変更（再生中の音にも即座に反映される）*/
    criAtomExCategory_SetVolumeByName(category_name, clamped_vol);
}

//==== カテゴリごとの音量を取得(カテゴリ名) ====
float SoundManager::GetCategoryVolume(const char* category_name) const
{
    if (!category_name) return 0.0f;

    return criAtomExCategory_GetVolumeByName(category_name);
}

//==== 特定の音(キューID)の音量を設定 ====
void SoundManager::SetSpecificSoundVolume(CriAtomExPlaybackId playback_id, float volume)
{
    if (playback_id == CRIATOMEX_INVALID_PLAYBACK_ID) return;

    float clamped_vol = (volume < 0.0f) ? 0.0f : (volume > 1.0f ? 1.0f : volume);

    /* 登録されている全プレーヤーに対してループ処理 */
    for (auto player : m_players)
    {
        if (player)
        {
            criAtomExPlayer_SetVolume(player, clamped_vol);
            criAtomExPlayer_Update(player, playback_id);

            /* 次の再生時に設定した音量が引き継がれないよう、プレーヤーの基本音量を1.0fに戻しておく */
            criAtomExPlayer_SetVolume(player, 1.0f);
        }
    }
}