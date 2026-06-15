
#ifndef SESSIONS_QUERY_H
#define SESSIONS_QUERY_H

//  see the documentation of sessions in docs/

/*  SESSIONS.H. */
/*  COVERS:
    -- SESSION INITIALIZATION --
    SESSION_PGCRYPTO
    SESSION_CREATE_TABLE
    
    -- SESSION CREATION & DELETION --
    SESSION_CREATE
    SESSION_DELETE
    
    -- SESSION LOOKUP --
    SESSION_INFO
    SESSION_LIST
    
    -- SESSION MANAGEMENT --
    SESSION_DELETE_EXPIRED
*/

#define SESSION_PGCRYPTO \
  "sessionPgcrypto"
#define SESSION_PGCRYPTO_QUERY \
  "CREATE EXTENSION IF NOT EXISTS pgcrypto;"

#define SESSION_CREATE_TABLE \
  "sessionCreateTable"
#define SESSION_CREATE_TABLE_QUERY \
  "CREATE UNLOGGED TABLE IF NOT EXISTS sessions ( \
  sessionToken     UUID PRIMARY KEY DEFAULT gen_random_uuid(), \
  sessionAccountId BIGINT NOT NULL, \
  sessionStart     TIMESTAMPTZ NOT NULL DEFAULT now(), \
  sessionEnd       TIMESTAMPTZ NOT NULL DEFAULT (now() + INTERVAL '1 hour') \
  );"
  
#define SESSION_CREATE \
  "sessionCreate"
#define SESSION_CREATE_QUERY \
  "INSERT INTO sessions (sessionAccountId) \
  VALUES ($1) \
  RETURNING sessionToken;"
  
#define SESSION_DELETE \
  "sessionDelete"
#define SESSION_DELETE_QUERY \
  "DELETE FROM sessions \
  WHERE sessionToken = $1;"
  
#define SESSION_INFO \
  "sessionInfo"
#define SESSION_INFO_QUERY \
  "SELECT \
  sessionToken, \
  sessionAccountId, \
  sessionStart, \
  sessionEnd \
  FROM sessions \
  WHERE sessionToken = $1;"
  
#define SESSION_LIST \
  "sessionList"
#define SESSION_LIST_QUERY \
  "SELECT \
  sessionToken, \
  sessionAccountId, \
  sessionStart, \
  sessionEnd \
  FROM sessions \
  LIMIT 100;" 
  
#define SESSION_DELETE_EXPIRED \
  "sessionDeleteExpired"
#define SESSION_DELETE_EXPIRED_QUERY \
  "DELETE FROM sessions \
  WHERE sessionEnd < now();"

#endif
