
#include "src/include/accounts.h"
#include "queries/include/accounts.h"

/*
static const int ACCOUNT_ID_PARAM_LENGTHS = {
  8
};

static const int ACCOUNT_ID_PARAM_FORMATS = {
  1
};
*/

static const int ACCOUNT_CREATE_PARAM_FORMATS[10] = {
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

static const int ACCOUNT_AUTH_EDIT_PARAM_LENGTHS[3] = {
  8, 32, 32
};
static const int ACCOUNT_AUTH_EDIT_PARAM_FORMATS[3] = {
  1, 1, 1
};

static const int ACCOUNT_STATUS_EDIT_PARAM_LENGTHS[2] = {
  8, 16
};
static const int ACCOUNT_STATUS_EDIT_PARAM_FORMATS[2] = {
  1, 1
};

static const int ACCOUNT_INFO_EDIT_PARAM_FORMATS[8] = {
  1, 1, 1, 1, 1, 1, 1, 1
};

int8 initializeAccountsDatabase(context* context)  {
  database* database = context->database;
  sqlExec(database, ACCOUNT_CREATE_TABLE_QUERY);
  
  sqlPrepare(database, 
             ACCOUNT_CREATE,
             ACCOUNT_CREATE_QUERY,
             ACCOUNT_CREATE_PARAM_COUNT);
  sqlPrepare(database, 
             ACCOUNT_DELETE,
             ACCOUNT_DELETE_QUERY, 1);
  sqlPrepare(database, 
             ACCOUNT_AUTH,
             ACCOUNT_AUTH_QUERY, 1);
  sqlPrepare(database, 
             ACCOUNT_AUTH_EDIT,
             ACCOUNT_AUTH_EDIT_QUERY,
             ACCOUNT_AUTH_EDIT_PARAM_COUNT);
  sqlPrepare(database,
             ACCOUNT_AUTH_CHECK_LAST_EDITED,
             ACCOUNT_AUTH_CHECK_LAST_EDITED_QUERY, 1);
  sqlPrepare(database, 
             ACCOUNT_STATUS,
             ACCOUNT_STATUS_QUERY, 1);
  sqlPrepare(database, 
             ACCOUNT_STATUS_EDIT,
             ACCOUNT_STATUS_EDIT_QUERY,
             ACCOUNT_STATUS_EDIT_PARAM_COUNT);
  sqlPrepare(database, 
             ACCOUNT_INFO,
             ACCOUNT_INFO_QUERY, 1);
  sqlPrepare(database, 
             ACCOUNT_INFO_EDIT,
             ACCOUNT_INFO_EDIT_QUERY,
             ACCOUNT_INFO_EDIT_PARAM_COUNT);
  sqlPrepare(database, 
             ACCOUNT_INFO_CHECK_LAST_EDITED,
             ACCOUNT_INFO_CHECK_LAST_EDITED_QUERY, 1);
  
  return 1;
}

void extractAccountAuth(accountAuth* dest, result* query) {
  copyValueToBlob256Bits(&dest->accountHash, query, 0, 0);
  copyValueToBlob256Bits(&dest->accountSalt, query, 0, 1);
}

void extractAccountInfo(accountInfo* dest, result* query) {
  dest->authLastEdited = be64toh(*(int64*) sqlGetValue(query, 0, 0));
  dest->infoLastEdited = be64toh(*(int64*) sqlGetValue(query, 0, 1));
  copyValueToString64Bytes(&dest->infoFirstName, query, 0, 2);
  copyValueToString64Bytes(&dest->infoMiddleName, query, 0, 3);
  copyValueToString64Bytes(&dest->infoLastName, query, 0, 4);
  dest->infoBirthday = be64toh(*(int64*) sqlGetValue(query, 0, 5));
  dest->infoContactMethod = be32toh(*(int32*) sqlGetValue(query, 0, 6));
  copyValueToString64Bytes(&dest->infoPhoneNumber, query, 0, 7);
  copyValueToString128Bytes(&dest->infoEmailAddress, query, 0, 8);
  dest->infoCreatedAt = be64toh(*(int64*) sqlGetValue(query, 0, 9));
}

void extractAccountStatus(accountStatus* dest, result* query) {
  copyValueToBlob128Bits(&dest->raw, query, 0, 0);
}

int8 accountCreate(context* context, accountAuth authSrc, accountInfo infoSrc, accountStatus statusSrc) {
  database* database = context->database;
  
  int32 beInfoContactMethod = htobe32(infoSrc.infoContactMethod);
  int64 beInfoBirthday = htobe64(infoSrc.infoBirthday);
  const uint8* ACCOUNT_CREATE_PARAMS[10] = {
    authSrc.accountHash.bytes,
    authSrc.accountSalt.bytes,
    (const uint8*) infoSrc.infoFirstName.buffer,
    (const uint8*) infoSrc.infoMiddleName.buffer,
    (const uint8*) infoSrc.infoLastName.buffer,
    (const uint8*) &beInfoBirthday,
    (const uint8*) &beInfoContactMethod,
    (const uint8*) infoSrc.infoPhoneNumber.buffer,
    (const uint8*) infoSrc.infoEmailAddress.buffer,
    statusSrc.raw.bytes
  };
  
  const int ACCOUNT_CREATE_PARAM_LENGTHS[10] = {
    32,
    32,
    infoSrc.infoFirstName.length,
    infoSrc.infoMiddleName.length,
    infoSrc.infoLastName.length,
    8,
    4,
    infoSrc.infoPhoneNumber.length,
    infoSrc.infoEmailAddress.length,
    16
  };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_CREATE,
          ACCOUNT_CREATE_PARAM_COUNT,
          (const char**) ACCOUNT_CREATE_PARAMS,
          ACCOUNT_CREATE_PARAM_LENGTHS,
          ACCOUNT_CREATE_PARAM_FORMATS,
          1);
  
  sqlClear(query);
  
  return 1;
}

int8 accountDelete(context* context, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_DELETE,
          1,
          (const char**)PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
  
  sqlClear(query);
  
  return 1;
}

int8 getAcountAuth(context* context, accountAuth* dest, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_AUTH,
          1,
          (const char**)PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
          
  extractAccountAuth(dest, query);
  sqlClear(query);
  
  return 1;
}

int8 accountAuthEdit(context* context, int64 accountId, accountAuth src) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[3] = {
    (const uint8*) &beAccountId,
    (const uint8*) src.accountHash.bytes,
    (const uint8*) src.accountSalt.bytes
  };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_AUTH_EDIT,
          ACCOUNT_AUTH_EDIT_PARAM_COUNT,
          (const char**)PARAMS,
          ACCOUNT_AUTH_EDIT_PARAM_LENGTHS,
          ACCOUNT_AUTH_EDIT_PARAM_FORMATS,
          1);
          
  sqlClear(query);
  
  return 1;
}

int8 accountAuthCheckLastEdited(context* context, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_AUTH_CHECK_LAST_EDITED,
          1,
          (const char**) PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
          
  sqlClear(query);
  
  return 1;
}

int8 getAccountStatus(context* context, accountStatus* dest, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_STATUS,
          1,
          (const char**)PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
          
  memcpy(dest->raw.bytes, sqlGetValue(query, 0, 0), 16);
  
  sqlClear(query);
  
  return 1;
}

int8 accountStatusEdit(context* context, int64 accountId, accountStatus src) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[2] = {
    (const uint8*) &beAccountId,
    (const uint8*) &src
  };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_STATUS_EDIT,
          ACCOUNT_STATUS_EDIT_PARAM_COUNT,
          (const char**) PARAMS,
          ACCOUNT_STATUS_EDIT_PARAM_LENGTHS,
          ACCOUNT_STATUS_EDIT_PARAM_FORMATS,
          1);
          
  sqlClear(query);
  
  return 1;
}

int8 getAccountInfo(context* context, accountInfo* dest, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_INFO,
          1,
          (const char**) PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
  
  extractAccountInfo(dest, query);
  
  sqlClear(query);
  
  return 1;
}

int8 accountInfoEdit(context* context, int64 accountId, accountInfo src) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  int64 beInfoBirthday = htobe64(src.infoBirthday);
  int32 beInfoContactMethod = htobe32(src.infoContactMethod);
  const uint8* PARAMS[8] = {
    (const uint8*) &beAccountId,
    src.infoFirstName.buffer,
    src.infoMiddleName.buffer,
    src.infoLastName.buffer,
    (const uint8*) &beInfoBirthday,
    (const uint8*) &beInfoContactMethod,
    src.infoPhoneNumber.buffer,
    src.infoEmailAddress.buffer
  };
  const int32 PARAM_LENGTHS[8] = {
    8,
    strnlen((char*)src.infoFirstName.buffer, 64),
    strnlen((char*)src.infoMiddleName.buffer, 64),
    strnlen((char*)src.infoLastName.buffer, 64),
    8,
    4,
    strnlen((char*)src.infoPhoneNumber.buffer, 64),
    strnlen((char*)src.infoEmailAddress.buffer, 128)
  };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_INFO_EDIT,
          ACCOUNT_INFO_EDIT_PARAM_COUNT,
          (const char**) PARAMS,
          PARAM_LENGTHS,
          ACCOUNT_INFO_EDIT_PARAM_FORMATS,
          1);
         
  sqlClear(query);
  
  return 1;
}

int8 accountInfoCheckLastEdited(context* context, int64 accountId) {
  database* database = context->database;
  
  int64 beAccountId = htobe64(accountId);
  const uint8* PARAMS[1] = {
    (const uint8*) &beAccountId
  };
  
  const int32 PARAM_LENGTHS[1] = { 8 };
  const int32 PARAM_FORMATS[1] = { 1 };
  
  result* query;
  query = sqlExecPrepared(database,
          ACCOUNT_INFO_CHECK_LAST_EDITED,
          1,
          (const char**) PARAMS,
          PARAM_LENGTHS,
          PARAM_FORMATS,
          1);
          
  sqlClear(query);
  
  return 1;
}

/*  ACCOUNTS.H  */
/*  COVERS:
    -- ACCOUNTS INITIALIZATION --
    ACCOUNT_CREATE_TABLE
    
    -- ACCOUNTS CREATION & DELETION --
    ACCOUNT_CREATE
    ACCOUNT_DELETE
    
    -- ACCOUNT AUTHENTICATION --
    ACCOUNT_AUTH
    ACCOUNT_AUTH_EDIT
    ACCOUNT_AUTH_CHECK_LAST_EDITED
    
    -- ACCOUNT STATUS & INFORMATION LOOKUP --
    ACCOUNT_STATUS
    ACCOUNT_STATUS_EDIT

    ACCOUNT_INFO
    ACCOUNT_INFO_EDIT
    ACCOUNT_INFO_CHECK_LAST_EDITED
*/
