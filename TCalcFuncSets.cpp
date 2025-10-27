#include "stdafx.h"
#include "TCalcFuncSets.h"
#include <stdlib.h>

float defaultValue = 0;

//���ɵ�dll���������dll�뿽����ͨ���Ű�װĿ¼��T0002/dlls/����,���ڹ�ʽ���������а�
void atomic_find_max(int DataLen, float &maxVal, float &maxIdx, float &fenmu, float* pfINa, float* pfINb, float* pfINc, float &maxIdxLast = defaultValue)
{

    bool filter_new = 1;

    int old_index = 0;
    short counter = 1;
    short max_delta_idx;
    short idx_slow, idx_fast;

    short valid_index[140];
    int valid_value[140];
    valid_index[0] = pfINa[0];
    valid_value[0] = 0;
    idx_slow = 0;
    max_delta_idx = 0;

    float max_delta = 1;

    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
            valid_value[counter] = pfINa[idx_fast];
            idx_slow = idx_fast;
            counter++;
        }
    }
    

    int temp = 0;
    float m_fenmu = 0;
    float max_index = 0;
    for (int i = 1; i < counter; i++)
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

        if (temp > max_delta)
        {
            max_delta = temp;
            max_index = valid_index[i];
            m_fenmu = valid_value[i - 1];
            maxIdxLast = valid_index[i - 1];
        } 
    }
    maxVal = max_delta;
    maxIdx = max_index;
	fenmu = m_fenmu;
}


void PeopleFilter(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
    //pfINa[0]  :  the most early data
    //pfINa[DataLen-1] :  the most recent data
    //DataLen : the length of the data given by the tdx swa

    int width = 7;
    int old_index = 0;
    short counter = 1;
	short idx_slow, idx_fast;   

    int* arr = (int*)malloc(DataLen * sizeof(int));
 
    short valid_index[140];
    int vaild_val[140];
	valid_index[0] = 0;
    vaild_val[0] = pfINa[0];
	idx_slow = 0; 

    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
			idx_slow = idx_fast;
            vaild_val[counter] = pfINa[idx_fast];
            counter++;
        }
    }

    //vaild_val[1] = 0;

    if (valid_index[1] < width * 2)
    {

    }
    else
    {
        for (int i = 0; i < width; i++)
        {
            pfOUT[i] = vaild_val[0];

        }
    }

    for (int i = 1; i < counter - 1; i++)
    {
        int ref_index = valid_index[i];
        for (int k = ref_index - width;k < ref_index + width; k++)
        {
            pfOUT[k] = vaild_val[i];
        }
    }

    int last_index = valid_index[counter - 1];

    if (DataLen - last_index < width )
    {
        for (int i = last_index - width; i < DataLen; i++)
        {
            pfOUT[i] = pfINa[last_index];
        }
    }
    else
    {
        for (int i = last_index - width; i < last_index + width; i++)
        {
            pfOUT[i] = pfINa[last_index];
        }
	}
    //for (int i = 0; i < counter; i++)
    //{
    //    pfOUT[i] = vaild_val[i];

    //}
}

void MaxDeltaDate(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{

#if 0
    int old_index = 0;
    short counter = 1;
    short max_delta_idx;
    short idx_slow, idx_fast;
    
    short valid_index[140];
    int valid_value[140];
    valid_index[0] = 0;
    valid_value[0] = pfINa[0];
    idx_slow = 0;
    max_delta_idx = 0;
    
    float max_delta = 1;
    
    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
            valid_value[counter] = pfINa[idx_fast];
            idx_slow = idx_fast;
            counter++;
        }
    }
    
    int temp = 0;
    int max_index = 0;
    for (int i = 2; i < counter; i++)
    {
        temp = valid_value[i - 1] - valid_value[i];
    
        if (temp > max_delta)
        {
            max_delta = temp;
            max_index = valid_index[i];
        }
    }

#else
    float max_delta, fenmu, max_index;

    atomic_find_max(DataLen, max_delta, max_index, fenmu, pfINa, pfINb, pfINc);
#endif
    float out = pfINb[(int)max_index] - 1000000;
    pfOUT[DataLen - 1] = out;
    pfOUT[DataLen - 2] = out;
    pfOUT[DataLen - 3] = out;
    pfOUT[DataLen - 4] = out;
}

void FindMaxDelta(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    ////pfINa[0] is the most early data
    //pfINa[DataLen-1] is the most recent data
    //DataLen is the length of the data given by the tdx swa
#if 0
    int old_index = 0;
    short counter = 1;
    short max_delta_idx;
    short idx_slow, idx_fast;
    
    short valid_index[140];
    int valid_value[140];
    valid_index[0] = 0;
    valid_value[0] = pfINa[0];
    idx_slow = 0;
    max_delta_idx = 0;
    
    float max_delta = 1;
    
    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
            valid_value[counter] = pfINa[idx_fast];
            idx_slow = idx_fast;
            counter++;
        }
    }
    
    int temp = 0;
    float fenmu = 0;
    for (int i = 2; i < counter; i++)
    {
        temp = valid_value[i - 1] - valid_value[i];
    
        //pfOUT[200 + i] = temp;
        /*temp = 100 * (temp / valid_value[i - 1]);*/
        if (temp > max_delta)
        {
                max_delta = temp;
                fenmu = valid_value[i - 1];
        }
        //pfOUT[250 + i] = max_delta;
        //pfOUT[300 + i] = fenmu;
    }

#else
	float max_delta, fenmu, max_idx;
    
	atomic_find_max(DataLen, max_delta, max_idx, fenmu, pfINa, pfINb, pfINc);
#endif

    pfOUT[DataLen - 1] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 2] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 3] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 4] = (max_delta / fenmu) * 100;

 }


// Find the Highest Price after the Max Delta Occurs  [150 Days]
// pfINa: Stock People data 
// pfINb: Stock Price data : H
void MaxDeltaMaxPrice(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    int search_time = 150;

    int old_index = 0;
    short counter = 1;
    short max_delta_idx;
    short idx_slow, idx_fast;

    short valid_index[140];
    int valid_value[140];
    valid_index[0] = 0;
    valid_value[0] = pfINa[0];
    idx_slow = 0;
    max_delta_idx = 0;

    float max_delta = 1;

    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
            valid_value[counter] = pfINa[idx_fast];
            idx_slow = idx_fast;
            counter++;
        }
    }

    int temp = 0;
    int max_index = 0;
    for (int i = 2; i < counter; i++)
    {
        temp = valid_value[i - 1] - valid_value[i];

        if (temp > max_delta)
        {
            max_delta = temp;
            max_index = valid_index[i];
        }
    }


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
    pfOUT[DataLen - 1] = out;
    pfOUT[DataLen - 2] = out;
    pfOUT[DataLen - 3] = out;
    pfOUT[DataLen - 4] = out;
}


// Find the Highest Yield in 100 percent after the Max Delta Occurs  [150 Days]
// pfINa: Stock People data 
// pfINb: Stock Price data : H
// IGNORE: IGNORE the decrese of the first period
void MaxDeltaMaxYield(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    int search_time = 150;

    int old_index = 0;
    short counter = 1;
    short max_delta_idx;
    short idx_slow, idx_fast;

    short valid_index[140];
    int valid_value[140];
    valid_index[0] = 0;
    valid_value[0] = pfINa[0];
    idx_slow = 0;
    max_delta_idx = 0;

    float max_delta = 1;

    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
            valid_value[counter] = pfINa[idx_fast];
            idx_slow = idx_fast;
            counter++;
        }
    }

    int temp = 0;
    int max_index = 0;
    for (int i = 2; i < counter; i++)//IGNORE: IGNORE the decrese of the first period : i = 2 
    {
        temp = valid_value[i - 1] - valid_value[i];

        if (temp > max_delta)
        {
            max_delta = temp;
            max_index = valid_index[i];
        }
    }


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
    pfOUT[DataLen - 1] = out;
    pfOUT[DataLen - 2] = out;
    pfOUT[DataLen - 3] = out;
    pfOUT[DataLen - 4] = out;
}

// pfINa: Stock People 
// pfINb: Close Price
// pfINc: MA5 
void AmplitudeWave(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    float max_delta, fenmu, p_stop, p_start;

	float max_val = -1;
	float min_val = 9999999;    
    float mean_val = 0;

    atomic_find_max(DataLen, max_delta, p_stop, fenmu, pfINa, pfINb, pfINc, p_start);
    

    for (int i = p_start; i <= p_stop; i++)
    {
        if (pfINb[i] > max_val)
        {
            max_val = pfINb[i];
        }
        else if (pfINb[i] < min_val) 
        {
			min_val = pfINb[i];
        }
		mean_val += pfINb[i];
    }
    
	mean_val = mean_val / (p_stop - p_start + 1);
    float out = 100 * ((max_val - min_val) / mean_val);
    pfOUT[DataLen - 1] = out;
    pfOUT[DataLen - 2] = out;
    pfOUT[DataLen - 3] = out;
    pfOUT[DataLen - 4] = out;
}



//���صĺ���
PluginTCalcFuncInfo g_CalcFuncSets[] = 
{
    {1,(pPluginFUNC)&PeopleFilter},
    {2,(pPluginFUNC)&MaxDeltaDate},
    {3,(pPluginFUNC)&FindMaxDelta},
    {4,(pPluginFUNC)&MaxDeltaMaxPrice},
    {5,(pPluginFUNC)&MaxDeltaMaxYield},
    {6,(pPluginFUNC)&AmplitudeWave},
    {0,NULL},
};

//������TCalc��ע�ắ��
BOOL RegisterTdxFunc(PluginTCalcFuncInfo** pFun)
{
    if(*pFun==NULL)
    {
        (*pFun)=g_CalcFuncSets;
        return TRUE;
    }
    return FALSE;
}
