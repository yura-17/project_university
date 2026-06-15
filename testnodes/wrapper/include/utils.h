
#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <endian.h>
#include "lib/mongoose/mongoose.h"
#include "wrapper/include/types.h"
#include "wrapper/include/json.h"
#include "wrapper/include/sql.h"

#define MAX_PARAMS_COUNT 16

typedef struct u_routeDispatch  routeDispatch;
typedef struct u_serviceContext serviceContext;
typedef void (*functionPointer)(httpConnection*, httpMessage*, serviceContext*);

typedef struct u_routeDispatch {
	const char* uri;
	functionPointer function; 
} routeDispatch;

typedef struct u_context {
	database* database;
	json* jsonData;
	json* jsonReply;
	result* sqlData;
	uint64* sessionToken;
	char* params[MAX_PARAMS_COUNT];
} context;

/* AI GENERATED */
static inline void int64tostr(int64 v, char *buf, size_t len) {
    snprintf(buf, len, "%lld", (long long) v);
}
/* END GEN */

static inline uint32 matchUri(httpMessage* message, const char* uri){
  return mg_match(message->uri, mg_str(uri), NULL);
}

#endif
