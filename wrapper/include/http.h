
#ifndef HTTP_H
#define HTTP_H

#include "lib/mongoose/mongoose.h"
#include "wrapper/include/types.h"
#include "wrapper/include/json.h"

static inline void managerInit(httpManager *serviceManager)
{
	mg_log_set(MG_LL_ERROR);
	mg_mgr_init(serviceManager);
}

static inline void managerFree(httpManager *serviceManager)
{
	mg_mgr_free(serviceManager);
}

static inline httpConnection *httpListen(
	httpManager *serviceManager,
	const char *url,
	mg_event_handler_t serviceHandler,
	void *serviceData)
{
	return mg_http_listen(serviceManager, url, serviceHandler, serviceData);
}

static inline void managerPoll(httpManager *serviceManager, uint32 timeout)
{
	mg_mgr_poll(serviceManager, timeout); //in ms!
}

static inline void httpReply(
	httpConnection *connection,
	uint32 status,
	const char *headers,
	const char *body)
{
	mg_http_reply(connection, status, headers, body);
}

static inline void httpReplyJson(
	httpConnection *connection,
	uint32 status,
	json *json)
{
	httpReply(connection, status, CONTENT_JSON, jsonStringify(json));
}

#endif
