
#ifndef SYSTEM_ACCOUNTS_H
#define SYSTEM_ACCOUNTS_H

#include "src/include/types.h"

int8 initializeAccountsDatabase(context* context);

int8 accountCreate(context* context, accountAuth authSrc, accountInfo infoSrc, accountStatus statusSrc);
int8 accountDelete(context* context, int64 accountId);

int8 getAccountAuth(context* context, accountAuth* dest, int64 accountId);
int8 accountAuthEdit(context* context, int64 accountId, accountAuth src);
int8 accountAuthCheckLastEdited(context* context, int64 accountId);

int8 getAccountInfo(context* context, accountInfo* dest, int64 accountId);
int8 accountInfoEdit(context* context, int64 accountId, accountInfo src);
int8 accountInfoCheckLastEdited(context* context, int64 accountId);

int8 getAccountStatus(context* context, accountStatus* dest, int64 accountId);
int8 accountStatusEdit(context* context, int64 accountId, accountStatus src);

#endif
