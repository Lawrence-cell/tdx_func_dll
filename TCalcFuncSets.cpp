#include "stdafx.h"
#include "TCalcFuncSets.h"
#include <stdlib.h>

//���ɵ�dll���������dll�뿽����ͨ���Ű�װĿ¼��T0002/dlls/����,���ڹ�ʽ���������а�

void PeopleFilter(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
    //pfINa[0]  :  the most early data
    //pfINa[DataLen-1] :  the most recent data
    //DataLen : the length of the data given by the tdx swa

    int width = 10;
    int old_index = 0;
    short counter = 1;
	short idx_slow, idx_fast;   

    int* arr = (int*)malloc(DataLen * sizeof(int));
 
    short valid_index[140];
	valid_index[0] = 0;
	idx_slow = 0; 

    for (idx_fast = 1;idx_fast < DataLen;idx_fast++)
    {
        if (pfINa[idx_fast] != pfINa[idx_slow])
        {
            valid_index[counter] = idx_fast;
			idx_slow = idx_fast;
            counter++;
        }
    }

    //for (int i = 0; i < counter; i++)
    //{
    //    valid_index[i] = valid_index[i] - i;
    //}

    if (valid_index[1] < width * 2)
    {

    }
    else
    {
        for (int i = 0; i < width; i++)
        {
            pfOUT[i] = pfINa[0];

        }
    }

    for (int i = 1; i < counter - 1; i++)
    {
        int ref_index = valid_index[i];
        for (int k = ref_index - width;k < ref_index + width; k++)
        {
            pfOUT[k] = pfINa[ref_index];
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
}

void MaxDeltaDate(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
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
    for (int i = 1; i < counter; i++)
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


    pfOUT[DataLen - 1] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 2] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 3] = (max_delta / fenmu) * 100;
    pfOUT[DataLen - 4] = (max_delta / fenmu) * 100;
}

void FindMaxDelta(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    //pfINa[0] is the most early data
    //pfINa[DataLen-1] is the most recent data
    //DataLen is the length of the data given by the tdx swa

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
    for (int i = 1; i < counter; i++)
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


        pfOUT[DataLen - 1] = (max_delta / fenmu) * 100;
        pfOUT[DataLen - 2] = (max_delta / fenmu) * 100;
        pfOUT[DataLen - 3] = (max_delta / fenmu) * 100;
        pfOUT[DataLen - 4] = (max_delta / fenmu) * 100;

 }


//���صĺ���
PluginTCalcFuncInfo g_CalcFuncSets[] = 
{
    {1,(pPluginFUNC)&PeopleFilter},
    {2,(pPluginFUNC)&TestPlugin2},
    {3,(pPluginFUNC)&FindMaxDelta},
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
