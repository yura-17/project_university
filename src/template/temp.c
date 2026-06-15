
#include "wrapper/include/server.h"
#include "queries/server.h"

#define HOST "http://127.0.0.1:"
#define PORT "3999"
#define URL HOST PORT

uint8 serviceRunning = 1;
routeDispatch serviceRouteDispatch[];

void templateHandler (httpConnection*, httpMessage*, serviceContext*);

static void serviceHandler(httpConnection* connection, uint32 event, void* eventData) {
	serviceContext* context = (serviceContext*) connection->fn_data;
	httpConnection* eventConnection = connection;
	httpMessage* message = (httpMessage*) eventData;

	switch (event) {
		case HTTP_OPEN:
		{
			
			break;
		}

		case HTTP_CLOSE:
		{
			
			break;
		}

		case HTTP_MSG:
		{
			for (int i = 0; serviceRouteDispatch[i].uri != NULL; i++) {
				if (matchUri(message, serviceRouteDispatch[i].uri)) {
					serviceRouteDispatch[i].function(connection, message, context);

				}

			}
			break;

		}

	}

}

void templateHandler(httpConnection* connection, httpMessage* message, serviceContext* context) {
  json* data = jsonParse(message->body.buf);
  
  if (data == NULL) {
  	printf("BAD DATA\n");
  	httpReply(connection, 400, CONTENT_JSON, STATUS_BAD);
  	return;
  }
  
  const char* requestType = jsonGetValue(data, "requestType");
  
  if (requestType == NULL || strcmp(requestType, "shutdown") != 0) {
  	printf("WRONG DATA\n");
  	httpReply(connection, 400, CONTENT_JSON, STATUS_BAD);
  	jsonDestroy(data);
  	return;
  }
  
  json* reply = jsonCreate();
  jsonSetValue(reply, "responseType", "server");
  jsonSetValue(reply, "responseMessage", "success");
  httpReplyJson(connection, 200, reply);
  
  jsonDestroy(data);
  jsonDestroy(reply);
  serviceRunning--;
  return;
}

/* ---- ROUTE DISPATCH ---- */
routeDispatch serviceRouteDispatch[] = {
  { "/server", templateHandler },
	{ NULL,        NULL }
};

int main() {
	database* muDatabase;
	sqlOpen("mu.db", &muDatabase);
	sqlExecute(muDatabase, STARTUP_SETUP_TABLES);
	
	serviceContext context;
	context.database = muDatabase;
	
	httpManager serviceManager;
	managerInit(&serviceManager);

	if (httpListen(&serviceManager, URL, serviceHandler, &context) == NULL) {
		printf(URL ", Error when attempting to listen, serviceHalt.\n");
		serviceRunning--;
	}
	while (serviceRunning) {
		managerPoll(&serviceManager, 1000);
	}
	
	printf("server shutdown.\n");

	managerFree(&serviceManager);
	sqlClose(muDatabase);
	return 0;
}

