
#include "wrapper/include/server.h"
#include "systems/include/auth.h"
#include "queries/auth.h"
#include "queries/server.h"

#define HOST "http://127.0.0.1:"
#define PORT "3001"
#define URL HOST PORT

uint8 serviceRunning = 1;
routeDispatch serviceRouteDispatch[];

void registerHandler (httpConnection*, httpMessage*, serviceContext*);
void loginHandler(httpConnection*, httpMessage*, serviceContext*);

void initAuthServerQueries(database* database) {
	sqlPrepare(database, "insertPending", INSERT_PENDING, 8);
	sqlPrepare(database, "selectPendingUuid", SELECT_PENDING_UUID, 1);
	sqlPrepare(database, "selectPendingPhoneNumber", SELECT_PENDING_PHONE_NUMBER, 1);
	sqlPrepare(database, "selectAccountsMatchIdAndPassword", SELECT_ACCOUNTS_MATCH_ID_AND_PASSWORD, 2);
	printf("auth queries initialized\n");
}

static void serviceHandler(httpConnection* connection, uint32 event, void* eventData) {
	serviceContext* context = (serviceContext*) connection->fn_data;
	httpConnection* eventConnection = connection;
	httpMessage* message = (httpMessage*) eventData;

	switch (event) {
		case HTTP_OPEN: {
			break;
		}

		case HTTP_CLOSE: {
			break;
		}

		case HTTP_MSG: {
			/*I kinda wanna pass the data through the context */
			json* data = jsonParseWithLength(message->body.buf, message->body.len);
			if (data == NULL) break;
			
			context->jsonData  = data;
			context->jsonReply = jsonCreate();
			
			for (int i = 0; serviceRouteDispatch[i].uri != NULL; i++) {
				if (matchUri(message, serviceRouteDispatch[i].uri)) {
					serviceRouteDispatch[i].function(connection, message, context);
				}
			}
			
			char* jsonStringData = jsonStringify(context->jsonData);
			printf("DATALOG: %s\n", jsonStringData);
			free(jsonStringData);
			jsonStringData = jsonStringify(context->jsonReply);
			printf("REPLYLOG: %s\n", jsonStringData);
			free(jsonStringData);
			
			if (context->jsonData)  jsonDestroy(context->jsonData);
			if (context->jsonReply) jsonDestroy(context->jsonReply);
			
			context->jsonData = NULL;
			context->jsonReply = NULL;
			
			break;
		}
	}
}

void registerHandler(httpConnection* connection, httpMessage* message, serviceContext* context) {
  database* database = context->database;
  json* data         = context->jsonData;
  json* reply        = context->jsonReply;
  char** params;     = context->params;
  
  params[0] = jsonGetValue(data, "phoneNumber");
  
  result* phoneNumber = sqlExecPrepared(database, "selectPendingPhoneNumber", 1, params);
  
  if (sqlRowCount(phoneNumber) > 0) {
  	printf("phoneNumber exists\n");
  	jsonSetValue(reply, "registerStatus", "phoneNumberExists");
  	httpReplyJson(connection, 200, reply);
  	sqlClear(phoneNumber);
  	jsonDestroy(reply);
  	jsonDestroy(data);
  	return;
  }
  
  sqlClear(phoneNumber);
  
  params[0] = jsonGetValue(data, "uuid");
  params[1] = jsonGetValue(data, "firstName");
  params[2] = jsonGetValue(data, "lastName");
  params[3] = jsonGetValue(data, "birthday");
  params[4] = "0";
  params[5] = jsonGetValue(data, "contactMethod");
  params[6] = jsonGetValue(data, "phoneNumber");
  params[7] = jsonGetValue(data, "email");
  
  result* insertResult = sqlExecPrepared(database, "insertPending", 8, params);
  
  if (sqlRowCount(insertResult) != 1) {
  	printf("error inserting pending info\n");
  	jsonSetValue(reply, "registerStatus", "error");
  	httpReplyJson(connection, 200, reply);
  	jsonDestroy(data);
  	jsonDestroy(reply);
  	return;
  }
  
  jsonSetValue(reply, "registerStatus", "registered");
  jsonSetValue(reply, "registerTempId", sqlGetValue(insertResult, 0, 0));
  
  printf("register success\n");
  
  httpReplyJson(connection, 200, reply);
  
  return;
}

void loginHandler(httpConnection* connection, httpMessage* message, serviceContext* context) {
	database* database = context->database;
	json* data         = context->jsonData;
	json* reply        = context->jsonReply;
	
	char* params[8];
	
	params[0] = jsonGetValue(data, "studentId");
	params[1] = jsonGetValue(data, "password");
	
	result* auth = sqlExecPrepared(database, "selectAccountsMatchIdAndPassword", 2, params);
	
	if (sqlRowCount(auth) != 1) {
		jsonSetValue(reply, "responseType", "login");
		jsonSetValue(reply, "authStatus", "failed");
		httpReplyJson(connection, 200, reply);
  	return;
	}
	
	sqlClear(auth);
	
	jsonSetValue(reply, "responseType", "login");
	jsonSetValue(reply, "authStatus", "success");
	
	httpReplyJson(connection, 200, reply);
}

/* ---- ROUTE DISPATCH ---- */
routeDispatch serviceRouteDispatch[] = {
  { "/register", registerHandler },
  { "/login", loginHandler },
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
	
	initAuthServerQueries(muDatabase);
	printf("OK.\n");
	
	serviceContext context;
	context.database = muDatabase;
	
	httpManager serviceManager;
	managerInit(&serviceManager);

	if (httpListen(&serviceManager, URL, serviceHandler, &context) == NULL) {
		printf(URL "Error when attempting to listen, serviceHalt.\n");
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

