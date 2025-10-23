#include "stdafx.h"
#include "TCalcFuncSets.h"

//���ɵ�dll���������dll�뿽����ͨ���Ű�װĿ¼��T0002/dlls/����,���ڹ�ʽ���������а�

void PeopleFilter(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
    //pfINa[0]  :  the most early data
    //pfINa[DataLen-1] :  the most recent data
    //DataLen : the length of the data given by the tdx swa

    float* pOld;
    float* pNew;
    float* pOut;
    int width = 10;
    int old_index = 0;
    
    pOld = pfINa;
    pNew = pfINa + 1;
    pOut = pfOUT;
    
    pfOUT[0]=pfINa[0];
    for (int i = 1;i < DataLen;i++)
    {
        if (*pNew == *pOld)
        {
            pNew++;
            continue;
        }

        // if (old_index == 0)
        // {
        //     width = 2;
        // } else
        // {
        //     width = 10;
        // }

        // first half
        while ((old_index < width) && (old_index < i))
        {
            *pOut = *pOld;
            pOut++;
            pOld++;
            old_index++;
        }

        while ((i - old_index) > width)
        {
            pOld++;
            *pOut = 0;
            pOut++;
            old_index++;
        }

        while (pOld != pNew)
        {
            *pOut = *pNew;
            pOut++;
            pOld++;
            old_index++;
        }
    }
}

void TestPlugin2(int DataLen,float* pfOUT,float* pfINa,float* pfINb,float* pfINc)
{
    for(int i=0;i<DataLen;i++)
    {
        pfOUT[i]=pfINa[i]+pfINb[i]+pfINc[i];
        pfOUT[i]=pfOUT[i]/3;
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
