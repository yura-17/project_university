
#include "wrapper/include/server.h"
#include "queries/system.h"
#include "queries/server.h"

#define HOST "http://127.0.0.1:"
#define PORT "9029"
#define URL HOST PORT

uint8 serviceRunning = 1;
routeDispatch serviceRouteDispatch[];

void initSystemServerQueries(database* database) {
	
}

void fetchPendingHandler(httpConnection*, httpMessage*, serviceContext*);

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
			printf("%.*s\n", message->body.len, message->body.buf);
			for (int i = 0; serviceRouteDispatch[i].uri != NULL; i++) {
				if (matchUri(message, serviceRouteDispatch[i].uri)) {
					serviceRouteDispatch[i].function(connection, message, context);

				}

			}
			break;

		}

	}

}

void fetchPendingHandler(httpConnection* connection, httpMessage* message, serviceContext* context) {
  database* database = context->database;
  json* data = jsonParse(message->body.buf);
  
  json* reply = jsonCreate(); 
  jsonSetValue(reply, "responseType", "fetchPending");
	json* array = jsonCreateArray();
  
	result* searchPendingQuery = sqlExec(database, SELECT_PENDING_10);
	printf("%d\n", sqlRowCount(searchPendingQuery));
	for (int i = 0; i < sqlRowCount(searchPendingQuery); i++) {
		json* entry = jsonCreate();
		
	  jsonSetValue(entry, "tempId", sqlGetValue(searchPendingQuery, i, 0));
	  jsonSetValue(entry, "uuid", sqlGetValue(searchPendingQuery, i, 1));
		jsonSetValue(entry, "firstName", sqlGetValue(searchPendingQuery, i, 2));
	  jsonSetValue(entry, "lastName", sqlGetValue(searchPendingQuery, i, 3));
	  jsonSetValue(entry, "birthday", sqlGetValue(searchPendingQuery, i, 4));
	  jsonSetValue(entry, "age", sqlGetValue(searchPendingQuery, i, 5));
	  jsonSetValue(entry, "contactMethod", sqlGetValue(searchPendingQuery, i, 6));
	  jsonSetValue(entry, "phoneNumber", sqlGetValue(searchPendingQuery, i, 7));
	  jsonSetValue(entry, "emailAddress", sqlGetValue(searchPendingQuery, i, 8));
		jsonArrayAdd(array, entry);
	}
	

	sqlClear(searchPendingQuery);

	jsonSetValueArray(reply, "listPending", array);

  
	const char* replyString = jsonStringify(reply);
  printf("%s\n", replyString);
  httpReply(connection, 200, CONTENT_JSON, replyString);
  free(replyString);

  jsonDestroy(reply);
  jsonDestroy(data);
  
  return;
}

/* ---- ROUTE DISPATCH ---- */
routeDispatch serviceRouteDispatch[] = {
  { "/fetchPending", fetchPendingHandler },
	{ NULL,        NULL }
};

int main() {
	database* muDatabase = sqlOpen("dbname=project_mu host=localhost port=5432");
	if (muDatabase == NULL) {
		printf("%s\n", PQerrorMessage(muDatabase));
		return 1;
	}
	sqlExec(muDatabase, CREATE_PENDING_TABLE);
	sqlExec(muDatabase, CREATE_ACCOUNTS_TABLE);
	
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

