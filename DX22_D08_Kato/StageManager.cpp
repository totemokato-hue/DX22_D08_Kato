/**
* @file		StageManager.cpp
* @brief	ステージ管理
* @author	伊奈拓杜
* @date		2026/12/17 (木)
* 
* @details
* 
* @note
* 
* @par		2026/12/17 (木)
*			・基本実装
*/

//＝＝＝インクルード＝＝＝
#include "StageManager.h"
#include "StageObject.h"
#include "RedHouse.h"
#include "WoodFence.h"
#include "Bush.h"
#include "Paul.h"
#include "UPaul.h"
#include "Siso.h"
#include "Suberidai.h"
#include "Wood.h"
#include "BlueCar.h"
#include "RedCar.h"
#include "BrokenBlueCar.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <utility>
#include <locale>
#include <memory>

namespace
{
    bool IsKnownType(const std::string& type)
    {
        return type == "RedHouse" ||
            type == "WoodFence" ||
            type == "Bush" ||
            type == "Paul" ||
            type == "UPaul" ||
            type == "Siso" ||
            type == "Suberidai" ||
            type == "Wood" ||
            type == "BlueCar" ||
            type == "RedCar" ||
            type == "BrokenBlueCar";
    }

    bool ReadFloat(const std::string& text, float& value)
    {
        std::istringstream stream(text);
        stream.imbue(std::locale::classic());
        if (!(stream >> value) || !std::isfinite(value)) return false;
        stream >> std::ws;
        return stream.eof();
    }

    template<class T>
    StageObject* MakeObject(const StageObjectData& data)
    {
        std::unique_ptr<T> object(new T());
        object->SetPos(data.pos.x, data.pos.y, data.pos.z);
        object->SetScale(data.scale.x, data.scale.y, data.scale.z);
        object->SetRotate(data.rotate.x, data.rotate.y, data.rotate.z);
        return object.release();
    }
}

bool StageManager::Load(const char* fileName)
{
    m_error.clear();
    std::ifstream file(fileName);
    if (!file)
    {
        m_error = std::string("Cannot open: ") + fileName;
        return false;
    }

    std::string line;
    if (!std::getline(file, line))
    {
        m_error = "Empty stage file";
        return false;
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    // Excel UTF-8 CSV の BOM に対応
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
    if (line != "Type,PosX,PosY,PosZ,ScaleX,ScaleY,ScaleZ,RotX,RotY,RotZ")
    {
        m_error = "Invalid CSV header";
        return false;
    }

    std::vector<StageObjectData> objects;
    int lineNo = 1;
    while (std::getline(file, line))
    {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find_first_not_of(" \t") == std::string::npos) continue;
        std::istringstream row(line);
        std::vector<std::string> cells;
        std::string cell;
        while (std::getline(row, cell, ',')) cells.push_back(cell);
        StageObjectData data{};
        bool valid = cells.size() == 10 && line.back() != ',';
        if (valid)
        {
            data.type = cells[0];
            float* values[] = { &data.pos.x, &data.pos.y, &data.pos.z,
                &data.scale.x, &data.scale.y, &data.scale.z,
                &data.rotate.x, &data.rotate.y, &data.rotate.z };
            valid = IsKnownType(data.type);
            for (int i = 0; valid && i < 9; ++i)
                valid = ReadFloat(cells[i + 1], *values[i]);
            valid = valid && data.scale.x > 0 && data.scale.y > 0 && data.scale.z > 0;
        }
        if (!valid)
        {
            m_error = "Invalid stage CSV line: " + std::to_string(lineNo);
            return false;
        }
        objects.push_back(data);
    }
    if (file.bad()) { m_error = "CSV read failed"; return false; }
    m_objects.swap(objects);
    return true;
}

StageObject* StageManager::CreateObject(const StageObjectData& data) const
{
    if (data.type == "RedHouse") return MakeObject<RedHouse>(data);
    if (data.type == "WoodFence") return MakeObject<WoodFence>(data);
    if (data.type == "Bush") return MakeObject<Bush>(data);
    if (data.type == "Paul") return MakeObject<Paul>(data);
    if (data.type == "UPaul") return MakeObject<UPaul>(data);
    if (data.type == "Siso") return MakeObject<Siso>(data);
    if (data.type == "Suberidai") return MakeObject<Suberidai>(data);
    if (data.type == "Wood") return MakeObject<Wood>(data);
    if (data.type == "BlueCar") return MakeObject<BlueCar>(data);
    if (data.type == "RedCar") return MakeObject<RedCar>(data);
    if (data.type == "BrokenBlueCar") return MakeObject<BrokenBlueCar>(data);
    return nullptr;
}
