
#include "src/include/database.h"
#include "queries/system.h"
#include "queries/sessions.h"
#include "queries/accounts.h"
#include "queries/pending.h"
#include "queries/auth.h"

/* table creation */
uint8 initializeSessionsTable(database* database) {
	sqlExec(database, SESSIONS_CREATE_TABLE);
	return 0;
}

uint8 initializeAccountsTable(database* database) {
	sqlExec(database, ACCOUNTS_CREATE_TABLE);
	return 0;
}

uint8 initializePendingTable(database* database) {
	sqlExec(database, PENDING_CREATE_TABLE);
	return 0;
}

/* statement preperation (persists only on one PGconn) */
uint8 initializeSessionsQueries(database* database) {
	sqlPrepare(database, NEW_SESSION, NEW_SESSION_QUERY, 1);
	sqlPrepare(database, TERMINATE_SESSION, TERMINATE_SESSION_QUERY, 1);
	sqlPrepare(database, SESSION_INFO, SESSION_INFO_QUERY, 1);
	return 0;
}

uint8 initializeAccountsQueries(database* database) {
	sqlPrepare(database, ACCOUNT_CREATE, ACCOUNT_CREATE_QUERY, 8);
	sqlPrelare(database, ACCOUNT_DELETE, ACCOUNT_DELETE_QUERY, 1);
	sqlPrepare(database, ACCOUNT_INFO, ACCOUNT_INFO_QUERY, 1);
	sqlPrepare(database, ACCOUNT_ENROLL, ACCOUNT_ENROLL_QUERY, 1);
	return 0;
}

uint8 initializePendingQueries(database* database) {
	sqlPrepare(database, PENDING_CREATE, PENDING_CREATE, 8);
	sqlPrepare(database, PENDING_DELETE, PENDING_DELETE_QUERY, 1);
	sqlPrepare(database, PENDING_FETCH, PENDING_FETCH_QUERY, 1);
	return 0;
}

/* api exposure */
uint8 initializeAccountsDatabase(database* database) {
	initializeAccountsTable(database);
	initializeAccountsQueries(database);
	return 0;
}

uint8 initializeSessionsDatabase(database* database) {
	initializeSessionsTable(database);
	initializeSessionsQueries(database);
	return 0;
}

uint8 initializePendingDatabase(database* database) {
	initializePendingTable(database);
	initializePendingQueries(database);
}

/* ADD:
- AUTH
- GRADES
- FINANCE
*/
