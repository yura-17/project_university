
#ifndef SQL_H
#define SQL_H

#include <libpq-fe.h>
#include "wrapper/include/types.h"

static inline database* sqlOpen(const char* connectionInfo) {
	database* database = PQconnectdb(connectionInfo);
	if (PQstatus(database) != CONNECTION_OK) {
		PQfinish(database);
		return NULL;
	}
	
	return database;
}

static inline void sqlClose(database* database) {
	if (database == NULL) return;
	PQfinish(database);
}

static inline result* sqlExec(database* database, const char* query) {
	return PQexec(database, query);
}

static inline result* sqlPrepare(database* database, const char* name, const char* query, int32 paramCount) {
	return PQprepare(database, name, query, paramCount, NULL);
}

static inline result* sqlExecPrepared(database* database, const char* name, int32 paramCount, const char* params[], const int32 *paramLengths, const int32 *paramFormats, int32 returnFormat) {
	return PQexecPrepared(database, name, paramCount, params, paramLengths, paramFormats, returnFormat);
}

static inline void sqlClear(result* result) {
	PQclear(result);
}

static inline int32 sqlGetLength(result* result, int32 row, int32 col) {
  return PQgetlength(result, row, col);
}

static inline char* sqlGetValue(result* result, int32 row, int32 col) {
	return PQgetvalue(result, row, col);
}

static inline int sqlRowCount(result* result) {
	return PQntuples(result);
}

static inline void copyValueToBlob256Bits(uint256* dest, result* result, int32 row, int32 col) {
  memcpy(dest->bytes, sqlGetValue(result, row, col), 32);
}

/*  basic extractor  */

static inline void copyValueToBlob128Bits(uint128* dest, result* result, int32 row, int32 col) {
  memcpy(dest->bytes, sqlGetValue(result, row, col), 16);
}

static inline void copyValueToString64Bytes(string64Bytes* dest, result* result, int32 row, int32 col) {
  dest->length = sqlGetLength(result, row, col);
  memcpy(dest->buffer, sqlGetValue(result, row, col), dest->length);
}

static inline void copyValueToString128Bytes(string128Bytes* dest, result* result, int32 row, int32 col) {
  dest->length = sqlGetLength(result, row, col);
  memcpy(dest->buffer, sqlGetValue(result, row, col), dest->length);
}

static inline void copyValueToString256Bytes(string256Bytes* dest, result* result, int32 row, int32 col) {
  dest->length = sqlGetLength(result, row, col);
  memcpy(dest->buffer, sqlGetValue(result, row, col), dest->length);
}

#endif
