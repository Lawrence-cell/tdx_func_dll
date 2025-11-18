#include "stdafx.h"
#include "TCalcFuncSets.h"
#include <stdlib.h>
#include <vector>
#include <iostream>
#include <algorithm>
#include <utility>
#include "resource1.h"
#include <fstream>
#include <sstream>
#include <cctype> // 用于 isdigit 函数
#include <algorithm>

float defaultValue = 0;

bool isAllDigits(const std::string& str) {
    // 检查字符串是否为空
    if (str.empty()) return false;

    // 检查每个字符是否为数字
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}


std::string CSV_LoadCSVFromResource()
{
    HMODULE hMod = GetModuleHandleA("TestPluginTCale.dll"); // DLL 名称，可改
    if (!hMod)
    {
        MessageBoxA(NULL, "hMod not found", "Error", 0);
        return {};
    }
       

    // 根据资源 ID 与资源类型加载
    HRSRC hRes = FindResourceA(hMod, MAKEINTRESOURCEA(IDR_CSV1), "CSV");
    if (!hRes)
    {
        MessageBoxA(NULL, "CSV not found", "Error", 0);
        return {};
    }
        

    DWORD size = SizeofResource(hMod, hRes);
    HGLOBAL hData = LoadResource(hMod, hRes);
    if (!hData)
        return {};

    const char* pData = (const char*)LockResource(hData);
    if (!pData)
        return {};

    return std::string(pData, size);
}

std::vector<std::vector<std::string>> CSV_ParseCSV(const std::string& csv)
{
    std::vector<std::vector<std::string>> rows;

    std::stringstream ss(csv);
    std::string line;

    while (std::getline(ss, line))
    {
        std::vector<std::string> cols;
        std::stringstream ls(line);
        std::string cell;

        while (std::getline(ls, cell, ','))  // 简单分割
        {
            cols.push_back(cell);
        }

        rows.push_back(cols);
    }

    return rows;
}

static void atomic_finalize(int DataLen, float *pfOUT, float res)
{
    int wr_len = (DataLen > 5) ? 5 : DataLen;

    for (int i = DataLen - wr_len; i < DataLen; i++)
    {
        if (i < 0)
        {
            continue;
        }

        pfOUT[i] = res;
    }
}

static void atomic_initialize(int DataLen, float *pfOUT)
{
    for (int i = 0; i < DataLen; i++)
    {
        pfOUT[i] = 0;
    }
}

static std::pair<std::vector<float>, std::vector<short>> atomic_getValidValandIdx(int DataLen, float *pfINa)
{
    std::vector<short> valid_index;
    std::vector<float> valid_value;

    short idx_slow, idx_fast;

    valid_index.push_back(0);
    valid_value.push_back(pfINa[0]);
    idx_slow = 0;

    for (idx_fast = 1; idx_fast < DataLen; idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index.push_back(idx_fast);
            valid_value.push_back(pfINa[idx_fast]);
            idx_slow = idx_fast;
        }
    }
    return std::make_pair(valid_value, valid_index);
}

static void atomic_find_max(int DataLen, int &maxVal, short &maxIdx, float &fenmu, float *pfINa, float *pfINb, float *pfINc, float &maxIdxLast = defaultValue)
{

    bool filter_new = 1;
    int temp;
    float m_fenmu = 1;

    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto &valid_value = valid_pair.first;
    auto &valid_index = valid_pair.second;

    maxVal = -1;
    maxIdx = -1;
    fenmu = 1;

    temp = 0;
    for (int i = 1; i < valid_index.size(); i++)
    {
        if (valid_value[i] == 0 || valid_value[i - 1] == 0)
        {
            continue;
        }

        if (filter_new)
        {
            if (valid_index[i] < 120)
            {
                continue;
            }
        }

        temp = valid_value[i - 1] - valid_value[i];

        if (temp > maxVal)
        {
            maxVal = temp;
            maxIdx = valid_index[i];
            fenmu = valid_value[i - 1];
            maxIdxLast = valid_index[i - 1];
        }
    }
}

//pfINa: Stock Number Held by fund (FINVALUE(247))
static void atomic_find_fundIncrease(int DataLen, float& maxVal, short& maxIdx, float& fenmu, float* pfINa, float* pfINb, float* pfINc, float& maxIdxLast = defaultValue)
{
	float temp;
	bool filter_new = 1;

    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    maxVal = -1;
    maxIdx = -1;
    fenmu = 1;

    temp = 0;
    for (int i = 1; i < valid_index.size(); i++)
    {
        if (valid_value[i] == 0 || valid_value[i - 1] == 0)
        {
            continue;
        }

        if (filter_new)
        {
            if (valid_index[i] < 120)
            {
                continue;
            }
        }

        temp = valid_value[i] / valid_value[i-1];

        if (temp > maxVal)
        {
            maxVal = temp;
            maxIdx = valid_index[i];
            fenmu = valid_value[i - 1];
            maxIdxLast = valid_index[i - 1];
        }
    }

}

// pfINa[0]  :  the most early data
// pfINa[DataLen-1] :  the most recent data
// DataLen : the length of the data given by the tdx swa
void PeopleFilter(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    int width = 7;
    int old_index = 0;
    short counter;

    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto &valid_val = valid_pair.first;
    auto &valid_index = valid_pair.second;

    counter = valid_index.size();

    if (counter == 1)
    {
        int tmp = (((width) < (DataLen)) ? (width) : (DataLen));
        for (short i = 0; i < tmp; i++)
        {
            pfOUT[i] = valid_val[0];
        }
    }
    else // at least 2 valid val
    {
        if (valid_index[1] < (width * 2 + 5))
        {
            pfOUT[0] = valid_val[0];
            pfOUT[valid_index[1]] = valid_val[1];
        }
        else
        {
            for (int i = 0; i < width; i++)
            {
                pfOUT[i] = valid_val[0];
            }

            for (int i = valid_index[1] - width; i < valid_index[1]; i++)
            {
                pfOUT[i] = valid_val[1];
            }
        }

        for (int i = 2; i < counter - 1; i++)
        {
            int last_idx = valid_index[i - 1];
            int current_idx = valid_index[i];
            for (int k = last_idx; k < last_idx + width; k++)
            {
                pfOUT[k] = valid_val[i - 1];
            }
            for (int k = current_idx - width; k < current_idx; k++)
            {
                pfOUT[k] = valid_val[i];
            }
        }

        if (counter >= 2)
        {
            int index_2 = valid_index[counter - 2];
            for (int k = index_2; k < index_2 + width; k++)
            {
                pfOUT[k] = valid_val[counter - 2];
            }
        }
        
 
        int last_index = valid_index[counter - 1];
        if (DataLen - last_index < width)
        {
            for (int i = last_index - width; i < DataLen; i++)
            {
                pfOUT[i] = pfINa[last_index];
            }
        }
        else
        {
            for (int i = last_index - width; i < last_index + width - 1; i++)
            {
                pfOUT[i] = pfINa[last_index];
            }
        }
    }
}

void MaxDeltaDate(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float fenmu;
    int max_delta;
    short max_index;

    atomic_find_max(DataLen, max_delta, max_index, fenmu, pfINa, pfINb, pfINc);

    float out = pfINb[(int)max_index] - 1000000;
    atomic_finalize(DataLen, pfOUT, out);
}

void FindMaxDelta(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{
    ////pfINa[0] is the most early data
    // pfINa[DataLen-1] is the most recent data
    // DataLen is the length of the data given by the tdx swa

    atomic_initialize(DataLen, pfOUT);

    float fenmu, res;
    int max_delta;
    short max_index;

    atomic_find_max(DataLen, max_delta, max_index, fenmu, pfINa, pfINb, pfINc);

    if (max_index < 0 || max_index >= DataLen)
    {
        atomic_finalize(DataLen, pfOUT, -1);
        return;
    }


    res = (max_delta / fenmu) * 100;
    atomic_finalize(DataLen, pfOUT, res);
}

// Find the Highest Price after the Max Delta Occurs  [150 Days]
// pfINa: Stock People data
// pfINb: Stock Price data : H
void MaxDeltaMaxPrice(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{

    atomic_initialize(DataLen, pfOUT);
    int search_time = 150;

    float fenmu, res;
    int max_delta;
    short max_index;
    atomic_find_max(DataLen, max_delta, max_index, fenmu, pfINa, pfINb, pfINc);

    int limit = DataLen - max_index > 150 ? (max_index + 150) : DataLen;
    float search_max = pfINb[max_index];
    for (int kk = max_index; kk < limit; kk++)
    {
        if (pfINb[kk] > search_max)
        {
            search_max = pfINb[kk];
        }
    }

    float out = search_max;
    atomic_finalize(DataLen, pfOUT, out);
}

// Find the Highest Yield in 100 percent after the Max Delta Occurs  [150 Days]
// pfINa: Stock People data
// pfINb: Stock Price data : H
// IGNORE: IGNORE the decrese of the first period
void MaxDeltaMaxYield(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{
    atomic_initialize(DataLen, pfOUT);
    int search_time = 150;

    float fenmu, res;
    int max_delta;
    short max_index;
    atomic_find_max(DataLen, max_delta, max_index, fenmu, pfINa, pfINb, pfINc);

    int limit = DataLen - max_index > 150 ? (max_index + 150) : DataLen;
    float start = pfINb[max_index];
    float search_max = pfINb[max_index];
    for (int kk = max_index; kk < limit; kk++)
    {
        if (pfINb[kk] > search_max)
        {
            search_max = pfINb[kk];
        }
    }

    float out = 100 * ((search_max - start) / start);
    atomic_finalize(DataLen, pfOUT, out);
}

// pfINa: Stock People
// pfINb: Close Price
// pfINc: MA5
void AmplitudeWave(int DataLen, float *pfOUT, float *pfINa, float *pfINb, float *pfINc)
{

    atomic_initialize(DataLen, pfOUT);
}

//Cal the lastest decrease value
//pfINa : Stock People
void Nminus0_Decrease(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	atomic_initialize(DataLen, pfOUT);

    float fenmu = 1;
    float LastestDecrease = -1;
    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;
    
	int len = valid_value.size();
    if (len > 1)
    {
		fenmu = valid_value[len - 2];
        if (fenmu != 0)
        {
            LastestDecrease = ((fenmu - (float)valid_value[len - 1]) / fenmu) * 100.0f;
        } 
    }

	atomic_finalize(DataLen, pfOUT, LastestDecrease);
}

//Cal the lastest decrease value
//pfINa : Stock People
void Nminus1_Decrease(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float fenmu = 1;
    float LastestDecrease = -1;
    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    int len = valid_value.size();
    if (len > 2)
    {
        fenmu = valid_value[len - 3];
        if (fenmu != 0)
        {
            LastestDecrease = ((fenmu - (float)valid_value[len - 2]) / fenmu) * 100.0f;
        }
    }

    atomic_finalize(DataLen, pfOUT, LastestDecrease);
}


//Cal the lastest decrease value
//pfINa : Stock People
void Nminus2_Decrease(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float fenmu = 1;
    float LastestDecrease = -1;
    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    int len = valid_value.size();
    if (len > 3)
    {
        fenmu = valid_value[len - 4];
        if (fenmu != 0)
        {
            LastestDecrease = ((fenmu - (float)valid_value[len - 3]) / fenmu) * 100.0f;
        }
    }

    atomic_finalize(DataLen, pfOUT, LastestDecrease);
}

void m_12decrese(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float res = -1;
    float factor = 0.05;
    float m_2025s1, m_2025s2, m_2025s3, m_2024s4;
	bool flag1, flag2;
    

    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    int len = valid_value.size();
    if (len > 4)
    {
        m_2024s4 = valid_value[len - 4]; // 2024 season 4
        m_2025s1 = valid_value[len - 3]; // 2025 season 1
        m_2025s2 = valid_value[len - 2]; // 2025 season 2
        m_2025s3 = valid_value[len - 1]; // 2025 season 3

		flag1 = (m_2024s4 > m_2025s1 * (1 + factor));
        flag2 = (m_2025s1 > m_2025s2 * (1 + factor));
       
        if (flag1 && flag2)
        {
			res = ((m_2024s4 - m_2025s2) / m_2024s4)  * 100.0f;
        }
    }
    atomic_finalize(DataLen, pfOUT, res);
}

void m_23decrese(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float res = -1;
    float factor = 0.05;
    float m_2025s1, m_2025s2, m_2025s3, m_2024s4;
    bool flag1, flag2;


    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    int len = valid_value.size();
    if (len > 3)
    {
        m_2025s1 = valid_value[len - 3]; // 2025 season 1
        m_2025s2 = valid_value[len - 2]; // 2025 season 2
        m_2025s3 = valid_value[len - 1]; // 2025 season 3

        flag1 = (m_2025s1 > m_2025s2 * (1 + factor));
        flag2 = (m_2025s2 > m_2025s3 * (1 + factor));

        if (flag1 && flag2)
        {
            res = ((m_2025s1 - m_2025s3) / m_2025s1) * 100.0f;
        }
    }
    atomic_finalize(DataLen, pfOUT, res);
}

void m_123decrese(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);

    float res = -1;
    float factor = 0.05;
    float m_2025s1, m_2025s2, m_2025s3, m_2024s4;
    bool flag1, flag2, flag3;


    auto valid_pair = atomic_getValidValandIdx(DataLen, pfINa);
    auto& valid_value = valid_pair.first;
    auto& valid_index = valid_pair.second;

    int len = valid_value.size();
    if (len > 4)
    {
        m_2024s4 = valid_value[len - 4]; // 2024 season 4
        m_2025s1 = valid_value[len - 3]; // 2025 season 1
        m_2025s2 = valid_value[len - 2]; // 2025 season 2
        m_2025s3 = valid_value[len - 1]; // 2025 season 3

        flag1 = (m_2024s4 > m_2025s1 * (1 + factor));
        flag2 = (m_2025s1 > m_2025s2 * (1 + factor));
        flag3 = (m_2025s2 > m_2025s3 * (1 + factor));

        if (flag1 && flag2 && flag3)
        {
            res = ((m_2024s4 - m_2025s3) / m_2024s4) * 100.0f;
        }
    }
    atomic_finalize(DataLen, pfOUT, res);
}



void findMaxfundIncrease(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);
    float fenmu;
    float max_increase;
    short max_index;
    atomic_find_fundIncrease(DataLen, max_increase, max_index, fenmu, pfINa, pfINb, pfINc);

    atomic_finalize(DataLen, pfOUT, max_increase);
}

//pfINa:FINVALUE(247)
//pfINb: Date Value ,
void findMaxfundIncreaseDate(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    atomic_initialize(DataLen, pfOUT);
    float fenmu;
    float max_increase;
    short max_index;
    atomic_find_fundIncrease(DataLen, max_increase, max_index, fenmu, pfINa, pfINb, pfINc);

    float out = pfINb[(int)max_index] - 1000000;
    atomic_finalize(DataLen, pfOUT, out);
}

std::string formatNumber(float num) {
    // 将浮点数四舍五入为整数
    int intNum = static_cast<int>(std::round(num));

    // 确保数字在有效范围内
    if (intNum < 1) intNum = 1;
    if (intNum > 999999) intNum = 999999;

    // 使用sprintf格式化
    char buffer[7]; // 6个字符 + 结束符
    std::snprintf(buffer, sizeof(buffer), "%06d", intNum);

    return std::string(buffer);
}

//# 13
void plot_signal_from_csv(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    int column_idx = 0;
    std::vector<int> signal_idx;
    std::vector<float> code_idx_float;

    atomic_initialize(DataLen, pfOUT);

    auto csv = CSV_LoadCSVFromResource();
    if (csv.empty())
    {
        MessageBoxA(NULL, "CSV not found", "Error", 0);
        return;
    }

    auto data = CSV_ParseCSV(csv);

    std::string msg;
    for (auto& row : data)
    {
        for (auto& cell : row)
        {
            msg += cell + " | ";
        }
        msg += "\n";
    }
    //MessageBoxA(NULL, msg.c_str(), "CSV Content", 0);

    // 测试输出 CSV 内容
    for (int i = DataLen - 1; i > DataLen - 10; i++)
    {
        pfOUT[i] = 100;
    }
    code_idx_float.push_back(-1);
    auto code_list = data[0];
    for (int i = 1; i < code_list.size(); i++)
    {
        code_idx_float.push_back(std::stof(code_list[i]));
    }
    auto it = std::find(code_idx_float.begin(), code_idx_float.end(), pfINb[DataLen - 1]);
    if (it != code_idx_float.end()) {
        column_idx =  std::distance(code_idx_float.begin(), it);
    }
    else
    {

    }



    for (int i = 2; i < data.size(); i++)
    {
        auto tmp = data[i];
        signal_idx.push_back(std::stoi(tmp[column_idx]));
    }

 
    //for (int i = 0; i < signal_idx.size(); i++)
    //{
    //    pfOUT[signal_idx[i]] = 36;
    //}

    //int a = std::stof(row_1[0]);
    //int b = std::stof(row_1[1]);

    //std::string msg;
    //for (auto& row : data)
    //{
    //    for (auto& cell : row)
    //    {
    //        msg += cell + " | ";
    //    }
    //    msg += "\n";
    //}

    //MessageBoxA(NULL, msg.c_str(), "CSV Content", 0);
    //atomic_finalize(DataLen, pfOUT, a);
}

// DO NOT TOUCH THIS 
// Register All functions here
PluginTCalcFuncInfo g_CalcFuncSets[] =
    {
        {1, (pPluginFUNC)&PeopleFilter},
        {2, (pPluginFUNC)&MaxDeltaDate},
        {3, (pPluginFUNC)&FindMaxDelta},
        {4, (pPluginFUNC)&MaxDeltaMaxPrice},
        {5, (pPluginFUNC)&MaxDeltaMaxYield},
        {6, (pPluginFUNC)&AmplitudeWave},
		{8, (pPluginFUNC)&Nminus0_Decrease},//1 consecutive decrease
        {9, (pPluginFUNC)&Nminus1_Decrease},//1 consecutive decrease
        {10, (pPluginFUNC)&Nminus2_Decrease},//1 consecutive decrease
        {11, (pPluginFUNC)&findMaxfundIncrease},
        {12, (pPluginFUNC)&findMaxfundIncreaseDate},
        {13, (pPluginFUNC)&plot_signal_from_csv},
		{14, (pPluginFUNC)&m_12decrese}, // 2 consecutive decrease
		{15, (pPluginFUNC)&m_23decrese}, // 2 consecutive decrease
		{16, (pPluginFUNC)&m_123decrese},// 3 consecutive decrease
        {0, NULL},
};

// DO NOT TOUCH THIS 
// Register All functions here
BOOL RegisterTdxFunc(PluginTCalcFuncInfo **pFun)
{
    if (*pFun == NULL)
    {
        (*pFun) = g_CalcFuncSets;
        return TRUE;
    }
    return FALSE;
}
