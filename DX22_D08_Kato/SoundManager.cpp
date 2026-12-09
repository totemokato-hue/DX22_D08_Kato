#include "SoundManager.h"
#include "Sound.h"


SoundManager::SoundManager()
    : m_pBGMVoice(NULL)
    , m_currentScene(-1)
    , m_prevScene(-1)
    , m_initialized(false)
{
}

SoundManager::~SoundManager()
{
    Uninit();
}

bool SoundManager::Init()
{
    if (m_initialized)
    {
        return true;
    }

    if (FAILED(InitSound()))
    {
        return false;
    }

    m_initialized = true;
    return true;
}

void SoundManager::Uninit()
{
    if (!m_initialized)
    {
        return;
    }

    StopAll();
    UnloadSceneSounds();
    UninitSound();

    m_currentScene = -1;
    m_prevScene = -1;
    m_initialized = false;
}

void SoundManager::Update(int currentScene)
{
    if (!m_initialized)
    {
        return;
    }

    if (m_currentScene != currentScene)
    {
        StopAll();

        if (m_currentScene != -1)
        {
            UnloadSceneSounds();
        }

        m_prevScene = m_currentScene;
        m_currentScene = currentScene;

        LoadSceneSounds(m_currentScene);
    }

    CleanupSE();
}

bool SoundManager::LoadSceneSounds(int scene)
{
    // Add LoadSceneSoundFile("path/to/file.wav") calls for each scene here.
    switch (scene)
    {
    case SOUND_SCENE_TITLE:
        break;

    case SOUND_SCENE_GAME:
        break;

    case SOUND_SCENE_RESULT:
        break;

    default:
        break;
    }

    return true;
}

bool SoundManager::LoadSceneSoundFile(const char* file)
{
    if (file == NULL)
    {
        return false;
    }
    for (int i = 0; i < static_cast<int>(m_sceneSoundFiles.size()); ++i)
    {
        if (m_sceneSoundFiles[i] == file)
        {
            return true;
        }
    }

    if (LoadSound(file) == NULL)
    {
        return false;
    }

    m_sceneSoundFiles.push_back(file);
    return true;
}

void SoundManager::UnloadSceneSounds()
{
    for (int i = 0; i < static_cast<int>(m_sceneSoundFiles.size()); ++i)
    {
        UnloadSound(m_sceneSoundFiles[i].c_str());
    }

    m_sceneSoundFiles.clear();
}

bool SoundManager::PlayBGM(const char* file)
{
    if (!m_initialized || file == NULL)
    {
        return false;
    }

    StopBGM();

    XAUDIO2_BUFFER* pBuffer = LoadSound(file);
    if (pBuffer == NULL)
    {
        return false;
    }

    m_pBGMVoice = PlaySound(pBuffer, true);
    return (m_pBGMVoice != NULL);
}

void SoundManager::StopBGM()
{
    if (m_pBGMVoice != NULL)
    {
        m_pBGMVoice->Stop();
        m_pBGMVoice->DestroyVoice();
        m_pBGMVoice = NULL;
    }
}

bool SoundManager::PlaySE(const char* file)
{
    if (!m_initialized || file == NULL)
    {
        return false;
    }

    XAUDIO2_BUFFER* pBuffer = LoadSound(file);
    if (pBuffer == NULL)
    {
        return false;
    }

    IXAudio2SourceVoice* pVoice = PlaySound(pBuffer);
    if (pVoice == NULL)
    {
        return false;
    }

    m_seVoices.push_back(pVoice);
    return true;
}

void SoundManager::StopSE()
{
    for (int i = 0; i < static_cast<int>(m_seVoices.size()); ++i)
    {
        if (m_seVoices[i] != NULL)
        {
            m_seVoices[i]->Stop();
            m_seVoices[i]->DestroyVoice();
        }
    }

    m_seVoices.clear();
}

void SoundManager::StopAll()
{
    StopBGM();
    StopSE();
}

void SoundManager::CleanupSE()
{
    int i = 0;

    while (i < static_cast<int>(m_seVoices.size()))
    {
        IXAudio2SourceVoice* pVoice = m_seVoices[i];

        if (pVoice == NULL)
        {
            m_seVoices.erase(m_seVoices.begin() + i);
            continue;
        }

        XAUDIO2_VOICE_STATE state;
        pVoice->GetState(&state);

        if (state.BuffersQueued == 0)
        {
            pVoice->DestroyVoice();
            m_seVoices.erase(m_seVoices.begin() + i);
        }
        else
        {
            ++i;
        }
    }
}

bool SoundManager::IsInitialized() const
{
    return m_initialized;
}

int SoundManager::GetCurrentScene() const
{
    return m_currentScene;
}

int SoundManager::GetPreviousScene() const
{
    return m_prevScene;
}