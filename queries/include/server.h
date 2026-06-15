
#ifndef SERVER_QUERY_H
#define SERVER_QUERY_H

#define CREATE_PENDING_TABLE \
  "CREATE TABLE IF NOT EXISTS pending ( \
    tempId SERIAL PRIMARY KEY, \
    uuid TEXT NOT NULL, \
    firstName TEXT NOT NULL, \
    lastName TEXT NOT NULL, \
    birthday TEXT NOT NULL, \
    age INTEGER NOT NULL, \
    contactMethod TEXT NOT NULL, \
    phoneNumber TEXT, \
    emailAddress TEXT \
  );"
  
#define CREATE_ACCOUNTS_TABLE \
  "CREATE TABLE IF NOT EXISTS accounts ( \
  studentId SERIAL PRIMARY KEY, \
  uuid TEXT NOT NULL, \
  password TEXT NOT NULL, \
  firstName TEXT NOT NULL, \
  lastName TEXT NOT NULL, \
  birthday TEXT NOT NULL, \
  age INTEGER NOT NULL, \
  contactMethod TEXT NOT NULL, \
  phoneNumber TEXT, \
  emailAddress TEXT \
  );"
  
  
#define STARTUP_SETUP_TABLES \
  CREATE_PENDING_TABLE CREATE_ACCOUNTS_TABLE
  
#endif
