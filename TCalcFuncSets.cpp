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

void TestPlugin2(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
    for(int i=0;i<DataLen;i++)
    {
        
        pfOUT[i]= pfINa[i];
    }
}

void FindMaxDelta(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
    //pfINa[0] is the most early data
    //pfINa[DataLen-1] is the most recent data
    //DataLen is the length of the data given by the tdx swa

    //float* pOld;
    //float* pNew;
    //int seasonDays = 0;
    //int seasonCount = 1;
    //int[100] people;
    //
    //pOld = pfINa;
    //pNew = pfINa;
    //for (int i = 0;i < DataLen;i++)
    //{
    //    if (*pNew == *pOld)
    //    {
    //        pNew++;
    //        seasonlen++;
    //        continue;
    //    }
    //    
    //    
    //}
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
