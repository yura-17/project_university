
#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <time.h>
#include <libpq-fe.h>
#include "lib/mongoose/mongoose.h"
#include "lib/cjson/cJSON.h"
//#include "lib/monocypher/monocypher.h"

typedef int8_t   int8;
typedef int16_t  int16;
typedef int32_t  int32;
typedef int64_t  int64;

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

typedef union {
  uint8 bytes[16];
  struct {
    uint64 low;
    uint64 high;
  };
} uint128;

typedef union {
  uint8 bytes[32];
  struct {
    uint128 low;
    uint128 high;
  };
} uint256;

typedef union {
  uint8 bytes[64];
  struct {
    uint256 low;
    uint256 high;
  };
} uint512;

typedef union {
  uint8 bytes[128];
  struct {
    uint512 low;
    uint512 high;
  };
} uint1024;

typedef struct {
  char* buffer;
  uint64 length;
} string;

typedef struct {
  uint8 buffer[64];
  uint64 length;
} string64Bytes;

typedef struct {
  uint8 buffer[128];
  uint64 length;
} string128Bytes;

typedef struct {
  uint8 buffer[256];
  uint64 length;
} string256Bytes;

#define string(s) { .buffer = (s), .length = sizeof(s) - 1 }

typedef struct tm dateTime;

/* SQL */
#define SQL_ROW   PGRESS_TUPLES_OK
#define SQL_OK    PGRESS_COMMAND_OK
#define SQL_ERROR PGRESS_FATAL_ERROR

typedef PGconn      database;
typedef PGresult    result;

/* MONGOOSE */
#define HTTP_OPEN  MG_EV_OPEN
#define HTTP_CLOSE MG_EV_CLOSE
#define HTTP_MSG   MG_EV_HTTP_MSG

typedef struct mg_addr         httpAddress;
typedef struct mg_mgr          httpManager;
typedef struct mg_connection   httpConnection;
typedef struct mg_http_message httpMessage;

/* CJSON */
typedef cJSON json;

/* MONOCYPHER */
/*
#define ARGON2_D  0
#define ARGON2_I  1
#define ARGON2_ID 2

typedef crypto_argon2_config argon2Config;
typedef crypto_argon2_inputs argon2Inputs;
typedef crypto_argon2_extras argon2Extras;
*/
/* BASIC RESPONSE */
#define CONTENT_JSON "Content-Type: application/json\r\n"
#define CONTENT_TEXT "Content-Type: text/plain\r\n"

#define STATUS_OK "{\"status\" : \"ok\"}"
#define STATUS_BAD "{\"status\" : \"bad\"}"
#define STATUS_ERROR "{\"status\" : \"error\"}"

#endif
