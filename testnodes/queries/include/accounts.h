#ifndef ACCOUNTS_QUERY_H
#define ACCOUNTS_QUERY_H

//  see the documentation of accounts in docs/.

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

#define ACCOUNT_CREATE_TABLE \
  "accountCreateTable"
#define ACCOUNT_CREATE_TABLE_QUERY \
  "CREATE TABLE IF NOT EXISTS accounts ( \
  authAccountId     BIGSERIAL PRIMARY KEY, \
  authLastEdited    TIMESTAMPTZ, \
  authPasswordHash  BYTEA NOT NULL, \
  authPasswordSalt  BYTEA NOT NULL, \
  infoLastEdited    TIMESTAMPTZ, \
  infoFirstName     TEXT NOT NULL, \
  infoMiddleName    TEXT NOT NULL, \
  infoLastName      TEXT NOT NULL, \
  infoBirthday      TIMESTAMPTZ NOT NULL, \
  infoContactMethod INT NOT NULL, \
  infoPhoneNumber   TEXT UNIQUE, \
  infoEmailAddress  TEXT UNIQUE, \
  infoAccountStatus BYTEA NOT NULL, \
  infoCreatedAt     TIMESTAMPTZ NOT NULL DEFAULT now() \
  );"

#define ACCOUNT_CREATE \
  "accountCreate"
#define ACCOUNT_CREATE_QUERY \
  "INSERT INTO accounts ( \
  authPasswordHash, \
  authPasswordSalt, \
  infoFirstName, \
  infoMiddleName, \
  infoLastName, \
  infoBirthday, \
  infoContactMethod, \
  infoPhoneNumber, \
  infoEmailAddress, \
  infoAccountStatus \
  ) \
  VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9, $10) \
  RETURNING authAccountId;"

#define ACCOUNT_CREATE_PARAM_COUNT 10

#define ACCOUNT_DELETE \
  "accountDelete"
#define ACCOUNT_DELETE_QUERY \
  "DELETE FROM accounts \
  WHERE authAccountId = $1;"

#define ACCOUNT_AUTH \
  "accountAuth"
#define ACCOUNT_AUTH_QUERY \
  "SELECT \
  authPasswordHash, \
  authPasswordSalt \
  FROM accounts \
  WHERE authAccountId = $1;"

#define ACCOUNT_AUTH_EDIT \
  "accountAuthEdit"
#define ACCOUNT_AUTH_EDIT_QUERY \
  "UPDATE accounts \
  SET \
  authLastEdited = now(), \
  authPasswordHash = $2, \
  authPasswordSalt = $3 \
  WHERE authAccountId = $1;"
  
#define ACCOUNT_AUTH_EDIT_PARAM_COUNT 3

#define ACCOUNT_AUTH_CHECK_LAST_EDITED \
  "accountAuthCheckLastEdited"
#define ACCOUNT_AUTH_CHECK_LAST_EDITED_QUERY \
  "SELECT authLastEdited \
  FROM accounts \
  WHERE authAccountId = $1 \
  AND ( \
  authLastEdited IS NULL OR \
  now() - authLastEdited > INTERVAL '1 month' \
  );"

#define ACCOUNT_STATUS \
  "accountStatus"
#define ACCOUNT_STATUS_QUERY \
  "SELECT infoAccountStatus \
  FROM accounts \
  WHERE authAccountId = $1;"

#define ACCOUNT_STATUS_EDIT \
  "accountStatusEdit"
#define ACCOUNT_STATUS_EDIT_QUERY \
  "UPDATE accounts \
  SET infoAccountStatus = $2 \
  WHERE authAccountId = $1;"
  
#define ACCOUNT_STATUS_EDIT_PARAM_COUNT 2


#define ACCOUNT_INFO \
  "accountInfo"
#define ACCOUNT_INFO_QUERY \
  "SELECT \
  authLastEdited, \
  infoLastEdited \
  infoFirstName, \
  infoMiddleName, \
  infoLastName, \
  infoBirthday, \
  infoContactMethod, \
  infoPhoneNumber, \
  infoEmailAddress \
  FROM accounts \
  WHERE authAccountId = $1;"
#define ACCOUNT_INFO_COLUMN_COUNT 10

#define ACCOUNT_INFO_EDIT \
  "accountInfoEdit"
#define ACCOUNT_INFO_EDIT_QUERY \
  "UPDATE accounts \
  SET \
  infoLastEdited = now(), \
  infoFirstName = $2, \
  infoMiddleName = $3, \
  infoLastName = $4, \
  infoBirthday = $5, \
  infoContactMethod = $6, \
  infoPhoneNumber = $7, \
  infoEmailAddress = $8 \
  WHERE authAccountId = $1;"
  
#define ACCOUNT_INFO_EDIT_PARAM_COUNT 8

#define ACCOUNT_INFO_CHECK_LAST_EDITED \
  "accountInfoCheckLastEdited"
#define ACCOUNT_INFO_CHECK_LAST_EDITED_QUERY \
  "SELECT infoLastEdited \
  FROM accounts \
  WHERE authAccountId = $1 \
  AND ( \
  infoLastEdited IS NULL OR \
  now() - infoLastEdited > INTERVAL '6 months' \
  );"

#endif
