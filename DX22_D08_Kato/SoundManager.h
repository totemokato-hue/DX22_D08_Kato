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

    //==== 初期化・更新・終了処理 ====
    void Initialize(const char* acf_path);
    void Update();
    void Finalize();

    //==== ACBファイルの読み込みと解放 ====
    bool LoadAcb(const std::string& key, const char* acb_path, const char* awb_path = nullptr);
    void UnloadAcb(const std::string& key);
    void UnloadAllAcb();

    //==== SEの再生（ACBキー + キュー名[キューID]）====
    CriAtomExPlaybackId PlaySE(const std::string& acb_key, const char* cue_name);
    CriAtomExPlaybackId PlaySE(const std::string& acb_key, CriAtomExCueId cue_id);

    //==== BGMの再生（フェードイン・クロスフェード対応）====
    CriAtomExPlaybackId PlayBGM(const std::string& acb_key, const char* cue_name, CriSint32 fade_in_ms = 0, CriSint32 fade_out_ms = 0);
    CriAtomExPlaybackId PlayBGM(const std::string& acb_key, CriAtomExCueId cue_id, CriSint32 fade_in_ms = 0, CriSint32 fade_out_ms = 0);

    //===== 再生の停止処理 ====
    void StopSpecificSound(CriAtomExPlaybackId playback_id);    // 特定のサウンドのみ停止
    void StopSE();                                              // 全てのSEを停止
    void StopBGM(CriSint32 fade_out_ms = 0);                    // BGMをフェードアウト（または即時）停止

    //==== 再生状態の判定（true：再生中 / false：停止・終了済み）====
    bool IsPlaying(CriAtomExPlaybackId playback_id) const;

    //==== カテゴリごとの音量設定・取得（0.0f ～ 1.0f）====
    void  SetCategoryVolume(const char* category_name, float volume);
    float GetCategoryVolume(const char* category_name) const;

    //==== 特定の音（キューID指定）の音量を設定（0.0f ～ 1.0f）====
    void SetSpecificSoundVolume(CriAtomExPlaybackId playback_id, float volume);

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