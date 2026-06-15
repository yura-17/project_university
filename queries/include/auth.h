
#ifndef AUTH_QUERY_H
#define AUTH_QUERY_H

#define INSERT_PENDING \
  "INSERT INTO pending ( \
    uuid, \
    firstName, \
    lastName, \
    birthday, \
    age, \
    contactMethod, \
    phoneNumber, \
    emailAddress \
  ) \
  VALUES ($1, $2, $3, $4, $5, $6, $7, $8) \
  RETURNING CAST(tempId AS TEXT) \
  ;"
  
#define SELECT_PENDING_UUID \
  "SELECT uuid FROM pending WHERE uuid = $1;"
  
#define SELECT_PENDING_PHONE_NUMBER \
  "SELECT phoneNumber \
  FROM pending \
  WHERE phoneNumber = $1 \
  ;"
  
#define SELECT_ACCOUNTS_MATCH_ID_AND_PASSWORD \
  "SELECT * FROM accounts WHERE studentId = $1 AND password = $2;"
  
#endif
