#pragma once
#include <cri_le_atom_ex.h>
#include <cri_le_atom_wasapi.h>
#include <vector>
#include <string>
#include <unordered_map>

class SoundManager
{
public:
    /* シングルトン取得 */
    static SoundManager& GetInstance()
    {
        static SoundManager instance;
        return instance;
    }

    //==== Press → Hold → Release SE管理用 ====
    struct PressHoldSEState
    {
        std::string acb_key;

        // キュー名
        std::string press_cue_name;
        std::string hold_cue_name;
        std::string release_cue_name;

        // キューID
        CriAtomExCueId press_cue_id = 0;
        CriAtomExCueId hold_cue_id = 0;
        CriAtomExCueId release_cue_id = 0;

        // 再生ID
        CriAtomExPlaybackId press_playback_id = CRIATOMEX_INVALID_PLAYBACK_ID;
        CriAtomExPlaybackId hold_playback_id = CRIATOMEX_INVALID_PLAYBACK_ID;

        //再生時間取得
        CriSint64 press_length_ms = -1;
        float elapsed_time_ms = 0.0f;

        bool use_cue_id = false;
        bool hold_started = false;
        bool active = false;
    };

    //==== 基本処理 ====
    void Initialize(const char* acf_path);
    void Update();
    void Finalize();

    //==== ACBファイルの読み込みと解放 ====
    bool LoadAcb(const std::string& key, const char* acb_path, const char* awb_path = nullptr);
    void UnloadAcb(const std::string& key);
    void UnloadAllAcb();

    //==== SEの再生（キー名 + キュー名[キューID]）====
    CriAtomExPlaybackId PlaySE(const std::string& acb_key, const char* cue_name);
    CriAtomExPlaybackId PlaySE(const std::string& acb_key, CriAtomExCueId cue_id);

    //==== Press → Hold → Release SEの再生　キュー名 ====
    PressHoldSEState StartPressHoldSE(const std::string& acb_key, const char* press_cue, const char* hold_cue, const char* release_cue);

    //==== Press → Hold → Release SEの再生　キューID ====
    PressHoldSEState StartPressHoldSE(const std::string& acb_key, CriAtomExCueId press_cue_id, CriAtomExCueId hold_cue_id, CriAtomExCueId release_cue_id);

    //==== Press → Hold → Release SEの再生 更新・停止処理 ====
    void UpdatePressHoldSE(PressHoldSEState& state, float delta_time, float lead_time_ms = 15.0f);
    void StopPressHoldSE(PressHoldSEState& state);

    //==== BGMの再生　(キー名, キュー名[キューID])（フェードイン・クロスフェード対応）====
    CriAtomExPlaybackId PlayBGM(const std::string& acb_key, const char* cue_name, CriSint32 fade_in_ms = 0, CriSint32 fade_out_ms = 0);
    CriAtomExPlaybackId PlayBGM(const std::string& acb_key, CriAtomExCueId cue_id, CriSint32 fade_in_ms = 0, CriSint32 fade_out_ms = 0);

    //===== 再生の停止処理 ====
    void StopSpecificSound(CriAtomExPlaybackId playback_id);    // 特定のサウンドのみ停止(キューID)
    void StopSE();                                              // 全てのSEを停止
    void StopBGM(CriSint32 fade_out_ms = 0);                    // BGMをフェードアウト（または即時）停止

    //==== 再生状態の判定（true：再生中 / false：停止・終了済み）====
    bool IsPlaying(CriAtomExPlaybackId playback_id) const;

    // 再生時間を取得（ミリ秒）
    CriSint64 GetCueLength(const std::string& acb_key, CriAtomExCueId cue_id) const;
    CriSint64 GetCueLength(const std::string& acb_key, const char* cue_name) const;

    //==== カテゴリごとの音量設定・取得（0.0f ～ 1.0f）====
    void  SetCategoryVolume(const char* category_name, float volume); //カテゴリ名, 音量
    float GetCategoryVolume(const char* category_name) const;  //カテゴリ名

    //==== 特定の音（キューID指定）の音量を設定（0.0f ～ 1.0f）====
    void SetSpecificSoundVolume(CriAtomExPlaybackId playback_id, float volume);  //キューID、音量

private:
    SoundManager() = default;
    ~SoundManager() = default;

    //==== プレーヤー生成用ヘルパー関数（作成と同時にリストへ自動登録する）====
    CriAtomExPlayerHn CreatePlayer(bool attach_fader = false);

    CriAtomDbasId        m_dbas_id    = CRIATOMDBAS_ILLEGAL_ID;
    CriAtomExVoicePoolHn m_voice_pool = nullptr;
    CriAtomExPlayerHn    m_se_player  = nullptr;
    CriAtomExPlayerHn    m_bgm_player = nullptr;

    //==== 全プレーヤーを一括管理するリスト ====
    std::vector<CriAtomExPlayerHn> m_players;

    //==== 複数のACBハンドルをキー付きで管理 ====
    std::unordered_map<std::string, CriAtomExAcbHn> m_acb_map;
};