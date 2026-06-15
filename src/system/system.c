
#include "src/include/system.h"

/* system */
uint8 systemShutdown() {
	
	return 0;
}

uint8 systemFetchInfo() {
	
	return 0;
}

uint8 systemSetFlags() {
	
	return 0;
}

uint8 systemCommand(serviceContext* context) {
	
	return 0;
}

uint8 systemBroadcast(serviceContext* context) {
	
	return 0;
}

/* account.c */
uint8 systemAccountFetchPending(serviceContext* context) {
	accountFetchPending(context);
	
	return 0;
}

uint8 systemAccountFetchEnroll(serviceContext* context) {
	accountFetchEnroll(context);
	return 0;
}

uint8 systemAccountPendingRespond(serviceContext* context) {
	accountPendingRespond(context);
	return 0;
}

uint8 systemAccountEnrollRespond(serviceContext* context) {
	accountEnrollRespond(context);
	return 0;
}

uint8 systemAccountChangeInfo(serviceContext* context) {
	accountChangeInfo(context);
	return 0;
}

uint8 systemAccountSetRole(serviceContext* context) {
	
	return 0;
}

uint8 systemAccountAssignStrand(serviceContext* context) {
	
	return 0;
}

uint8 systemAccountAssignCourse(serviceContext* context) {
	
	return 0;
}

uint8 systemAccountSetSanction(serviceContext* context) {
	
	return 0;
}

/* session.c */
uint8 systemFetchSessions(serviceContext* context) {
	
	return 0;
}

uint8 systemTerminateSession(serviceContext* context) {
	
	return 0;
}

uint8 systemTerminateSystemSessions(serviceContext* context) {
	
	return 0;
}
