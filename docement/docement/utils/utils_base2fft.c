/*******************************************************************************
|  File Name:  utils_base2fft.c
|  Description:  Implementation of the Base-2 FFT utility
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "utils_base2fft.h"
#include "CH58x_common.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsBase2FFT_BitReverse
Parameters(in)  : pxDataFFT:Pointer to the FFT data to be calculated
                  usDataNum:The number of the FFT data to be calculated
Parameters(out) : None
Return value    : None
Description     : The FFT complex data bit reverse Calculation
|******************************************************************************/
static void UtilsBase2FFT_BitReverse( xComplexFloat_t* pxDataFFT, uint16_t usDataNum )
{
    int j = 0;
    int k;
    xComplexFloat_t xTemp;

    for( int i = 0; i < usDataNum - 1; i++ ) {
        if( i < j ) {
            xTemp = pxDataFFT[i];
            pxDataFFT[i] = pxDataFFT[j];
            pxDataFFT[j] = xTemp;
        }
        for( k = usDataNum >> 1; j >= k; k >>= 1 ) {
            j -= k;
        }
        j += k;
    }
}

/*******************************************************************************
Name            : UtilsBase2FFT_Calculate
Parameters(in)  : pxDataFFT:Pointer to the FFT data to be calculated
                  usDataNum:The number of the FFT data to be calculated
Parameters(out) : None
Return value    : None
Description     : Standard Base-2 FFT Calculation
|******************************************************************************/
void UtilsBase2FFT_Calculate( xComplexFloat_t* pxDataFFT, uint16_t usDataNum, bool bInverseFlag )
{
    float ang = 2 * 3.14159265f;
    float wl;
    float wi;
    float wr;
    float xi;
    float yi;
    xComplexFloat_t xTempU;
    xComplexFloat_t xTempV;

    UtilsBase2FFT_BitReverse( pxDataFFT, usDataNum );

    if ( bInverseFlag ) {
        ang = -ang;
    }

    for( int len = 2; len <= usDataNum; len <<= 1 ) {
        ang /= len;
        wl = cosf( ang );
        wi = sinf( ang );
        for( int i = 0; i < usDataNum; i += len ) {
            wr = 1;
            for( int j = 0; j < len / 2; j++ ) {
                xTempU = pxDataFFT[i + j];
                xTempV.fReal = wr * pxDataFFT[i + j + len / 2].fReal - wi * pxDataFFT[i + j + len / 2].fImag;
                xTempV.fImag = wr * pxDataFFT[i + j + len / 2].fImag + wi * pxDataFFT[i + j + len / 2].fReal;
                pxDataFFT[i + j].fReal = xTempU.fReal + xTempV.fReal;
                pxDataFFT[i + j].fImag = xTempU.fImag + xTempV.fImag;
                pxDataFFT[i + j + len / 2].fReal = xTempU.fReal - xTempV.fReal;
                pxDataFFT[i + j + len / 2].fImag = xTempU.fImag - xTempV.fImag;
                xi = wr * wl - wi * wi;
                yi = wr * wi + wi * wl;
                wr = xi;
                wi = yi;
            }
        }
    }
    /* Inverse FFT */
    if( bInverseFlag ) {
        for( int i = 0; i < usDataNum; i++ ) {
            pxDataFFT[i].fReal /= usDataNum;
            pxDataFFT[i].fImag /= usDataNum;
        }
    }
}

/*******************************************************************************
Name            : UtilsBase2FFT_GetMag
Parameters(in)  : pxDataFFT:Pointer to the FFT data to be calculated
                  usDataNum:The number of the FFT data to be calculated
Parameters(out) : pusMag:Pointer to the frequency result
Return value    : None
Description     : Get Base-2 FFT result amplitude
|******************************************************************************/
void UtilsBase2FFT_GetMag( xComplexFloat_t* pxDataFFT, uint16_t usDataNum, uint16_t* pusMag )
{
    int32_t siRealFFT;
    int32_t siImagFFT;

    for ( int i = 0; i < usDataNum / 2; i++ ) {
        siRealFFT = pxDataFFT[i].fReal;
        siImagFFT = pxDataFFT[i].fImag;
        pusMag[i] = sqrtf( siRealFFT * siRealFFT + siImagFFT * siImagFFT );
    }
}
