/*
** MCWQREncode - Omnis / QRCode Generation External Component
** Manages erros messages from last operation
*/

#include "CGlobal.h"

CGlobal *CGlobal::instance = nullptr;

CGlobal::CGlobal()
{
    initMessage();
}

CGlobal *CGlobal::GetInstance()
{
    if (instance == nullptr) {
        instance = new CGlobal();
    }

    return instance;
}

void CGlobal::initMessage()
{
    message = L"";
}

void CGlobal::setMessage(const std::wstring &valor)
{
    message = valor;
}

std::wstring CGlobal::getMessage() const
{
    return message;
}
