/**
* @file     StageManager.h
* @brief    ステージ管理
* @author   伊奈拓杜
*/

#pragma once

//＝＝＝インクルード＝＝＝
#include <vector>
#include <string>
#include "StageData.h"

//＝＝＝前方宣言＝＝＝
class StageObject;

//＝＝＝クラス宣言＝＝＝
class StageManager
{
public:
    // CSV読み込み
    bool Load(const char* fileName);

    // CSV保存
    bool Save(
        const char* fileName,
        const std::vector<StageObjectData>& objects
    );

    // エラー取得
    const std::string& GetError() const
    {
        return m_error;
    }

    // 配置情報取得
    const std::vector<StageObjectData>&
        GetObjects() const
    {
        return m_objects;
    }

    // オブジェクト生成
    StageObject* CreateObject(
        const StageObjectData& data
    ) const;

private:
    // 配置情報
    std::vector<StageObjectData> m_objects;

    // エラー情報
    std::string m_error;
};