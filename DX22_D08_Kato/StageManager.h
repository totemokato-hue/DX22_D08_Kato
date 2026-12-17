/**
* @file     StageManager.h
* @brief    ステージ管理
* @author   伊奈拓杜
* @date     2026/12/17 (木)
* 
* @details
* 
* @note
*/

#pragma once

//＝＝＝インクルード＝＝＝
#pragma once
#include <vector>
#include <string>
#include "StageData.h"

class StageObject;

// ステージ配置の読み込み・生成
class StageManager
{
public:
    // 成功時のみ配置データを更新
    bool Load(const char* fileName);
    const std::string& GetError() const { return m_error; }
    const std::vector<StageObjectData>& GetObjects() const { return m_objects; }

    // 生成したオブジェクトの所有権は呼び出し側へ渡す
    StageObject* CreateObject(const StageObjectData& data) const;

private:
    std::vector<StageObjectData> m_objects;
    std::string m_error;
};
