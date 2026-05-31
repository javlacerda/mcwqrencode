#ifndef _CGLOBAL_H
#define _CGLOBAL_H

#include <string>

class CGlobal
{
private:
    CGlobal();

    static CGlobal *instance;
    std::wstring message;

public:
    static CGlobal *GetInstance();

    void initMessage();
    void setMessage(const std::wstring &valor);
    std::wstring getMessage() const;
};

#endif