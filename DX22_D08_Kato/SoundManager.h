#pragma once

#include <xaudio2.h>
#include <vector>
#include <string>

enum SOUND_SCENE
{
    SOUND_SCENE_TITLE = 0,
    SOUND_SCENE_GAME = 1,
    SOUND_SCENE_RESULT = 2
};

class SoundManager
{
public:
    SoundManager();
    ~SoundManager();

    bool Init();
    void Uninit();
    void Update(int currentScene);

    bool PlayBGM(const char* file);
    void StopBGM();

    bool PlaySE(const char* file);
    void StopSE();
    void StopAll();

    bool IsInitialized() const;
    int GetCurrentScene() const;
    int GetPreviousScene() const;

private:
    SoundManager(const SoundManager&);
    SoundManager& operator=(const SoundManager&);

    bool LoadSceneSounds(int scene);
    void UnloadSceneSounds();
    bool LoadSceneSoundFile(const char* file);
    void CleanupSE();

private:
    IXAudio2SourceVoice* m_pBGMVoice;
    std::vector<IXAudio2SourceVoice*> m_seVoices;

    int m_currentScene;
    int m_prevScene;

    std::vector<std::string> m_sceneSoundFiles;
    bool m_initialized;
};
