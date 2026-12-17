/**
* @file     StageData.h
* @brief    ステージの情報
* @author   伊奈拓杜
* @date     2026/12/17 (木)
* 
* @details
* 
* @note
*/

#pragma once
#include <DirectXMath.h>
#include <string>

// ステージオブジェクトの配置情報
struct StageObjectData
{
    std::string type;
    DirectX::XMFLOAT3 pos;
    DirectX::XMFLOAT3 scale;
    DirectX::XMFLOAT3 rotate;
};
