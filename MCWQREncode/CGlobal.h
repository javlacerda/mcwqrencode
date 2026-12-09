#ifndef _CGLOBAL_H
#define _CGLOBAL_H

#include <string>

/*
** Keeps the error message of the last operation.
** There is one instance per thread, so that Omnis Server threads do not see each other's messages.
*/
class CGlobal
{
private:
   CGlobal() = default;

   std::string message;

public:
   static CGlobal *GetInstance();

   void initMessage();
   void setMessage(const std::string &valor);
   std::string getMessage() const;
};

#endif
