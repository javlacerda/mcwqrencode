/*
** MCWQREncode - Omnis / QRCode Generation External Component
** Manages the error message of the last operation
*/

#include "CGlobal.h"

CGlobal *CGlobal::GetInstance()
{
   static thread_local CGlobal instance;
   return &instance;
}

void CGlobal::initMessage()
{
   message.clear();
}

void CGlobal::setMessage(const std::string &valor)
{
   message = valor;
}

std::string CGlobal::getMessage() const
{
   return message;
}
