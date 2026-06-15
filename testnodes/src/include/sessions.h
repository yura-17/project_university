
#ifndef SYSTEM_SESSIONS_H
#define SYSTEM_SESSIONS_H

#include "wrapper/include/server.h"
#include "src/include/types.h"

uint8 setupSystemSessions();
uint8 terminateSystemSessions();

uint8 newSession();
uint8 terminateSession();

uint8 fetchSessions();
uint8 uptime();

uint8 sessionTimeout();
uint8 extendSessionTimeout();

#endif
