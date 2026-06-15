
#ifndef SYSTEM_DATABASE_H
#define SYSTEM_DATABASE_H

#include "wrapper/include/server.h"
#include "src/include/types.h"

uint8 initializeAccountsDatabase(database* database);
uint8 initializeSessionsDatabase(database* database);
uint8 initializePendingDatabase(database* database);

#endif
