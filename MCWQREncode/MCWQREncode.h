#ifndef _MCW_QR_ENCODE_H
#define _MCW_QR_ENCODE_H

#include <extcomp.he>

#define LIB_RES_NAME 1000

const qlong cEncode2PNGFunction = 1;
const qlong cEncode2PNGFileFunction = 2;
const qlong cGetErrorMessageFunction = 3;

qbool MCWEncode2PNG(EXTCompInfo *pEci);
qbool MCWEncode2PNGFile(EXTCompInfo *pEci);
qbool MCWMethodCall(EXTCompInfo *pEci);
void MCWGetErrorMessage(EXTCompInfo *pEci);

#endif