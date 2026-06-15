
#ifndef SYSTEM_SYSTEM_H
#define SYSTEM_SYSTEM_H

#include "wrapper/include/server.h"
#include "src/include/account.h"
#include "src/include/types.h"

uint8 systemShutdown(serviceContext* context);
uint8 systemFetchInfo(serviceContext* context);
uint8 systemSetFlags(serviceContext* context);

uint8 systemCommand(serviceContext* context);
uint8 systemBroadcast(serviceContext* context);

/* account.c */
uint8 systemAccountFetchPending(serviceContext* context);
uint8 systemAccountFetchEnroll(serviceContext* context)

uint8 systemAccountPendingRespond(serviceContext* context);
uint8 systemAccountEnrollRespond(serviceContext* context);
uint8 systemAccountChangeInfo(serviceContext* context);

uint8 systemAccountSetRole(serviceContext* context);
uint8 systemAccountAssignStrand(serviceContext* context);
uint8 systemAccountAssignCourse(serviceContext* context);
uint8 systemAccountSetSanction(serviceContext* context);

/* session.c */
uint8 systemFetchSessions(serviceContext* context);
uint8 systemTerminateSession(serviceContext* context);
uint8 systemTerminateSystemSessions(serviceContext* context);

#endif
