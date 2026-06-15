
#ifndef PENDING_QUERY_H
#define PENDING_QUERY_H

//  see the documentation of pending in docs/.

/*  PENDING.H. */
/*  COVERS:
    -- PENDING INITIALIZATION --
    PENDING_CREATE_TABLE
    
    -- PENDING CREATION & DELETION --
    PENDING_CREATE
    PENDING_DELETE
    
    -- PENDING LOOKUP --
    PENDING_INFO
    PENDING_LIST
*/

#define PENDING_CREATE_TABLE \
  "pendingCreateTable"
#define PENDING_CREATE_TABLE_QUERY \
  "CREATE TABLE IF NOT EXISTS pending ( \
  infoTempId        BIGSERIAL PRIMARY KEY, \
  infoFirstName     TEXT NOT NULL, \
  infoLastName      TEXT NOT NULL, \
  infoBirthday      TIMESTAMPTZ NOT NULL, \
  infoContactMethod INT NOT NULL, \
  infoPhoneNumber   TEXT NOT NULL, \
  infoEmailAddress  TEXT NOT NULL, \
  infoCreatedAt     TIMESTAMPTZ NOT NULL DEFAULT now() \
  );"
  
#define PENDING_CREATE \
  "pendingCreate"
#define PENDING_CREATE_QUERY \
  "INSERT INTO pending ( \
  infoFirstName, \
  infoLastName, \
  infoBirthday, \
  infoContactMethod, \
  infoPhoneNumber, \
  infoEmailAddress \
  ) \
  VALUES ($1, $2, $3, $4, $5, $6) \
  RETURNING infoTempId;"
  
#define PENDING_DELETE \
  "pendingDelete"
#define PENDING_DELETE_QUERY \
  "DELETE FROM pending \
  WHERE infoTempId = $1;"
  
#define PENDING_INFO \
  "pendingInfo"
#define PENDING_INFO_QUERY \
  "SELECT \
  infoTempId, \
  infoFirstName, \
  infoLastName, \
  infoContactMethod, \
  infoPhoneNumber, \
  infoEmailAddress \
  FROM pending \
  WHERE infoTempId = $1;"
  
#define PENDING_LIST \
  "pendingList"
#define PENDING_LIST_QUERY \
  "SELECT \
  infoTempId, \
  infoFirstName, \
  infoLastName, \
  infoContactMethod, \
  infoPhoneNumber, \
  infoEmailAddress \
  FROM pending \
  LIMIT 10;" 
  
#endif 
