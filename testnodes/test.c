
#include <stdio.h>
#include "wrapper/include/server.h"
#include "src/include/accounts.h"

/* accounts Structure */
accountAuth   myAuth;
accountInfo   myInfo;
accountStatus myStatus;

accountAuth   hisAuth;
accountInfo   hisInfo;
accountStatus hisStatus;

int main() {
  /*
  context context;
  context.database = sqlOpen("dbname=testdb");
  
  initializeAccountsDatabase(&context);
  
  
  sqlClose(context.database);
  */
  
  const char* myString = "Hello, World!";
  uint8 myHash[32];
  uint8 mySalt[32];
  
  hash32Bytes(myHash, (uint8*)myString);
  salt32Bytes(mySalt);
  
  for (int i = 0; i < 32; i++)
    printf("%02x", myHash[i]);
  printf("\n");
  for (int i = 0; i < 32; i++)
    printf("%02x", mySalt[i]);
  printf("\n");
  
  return 0;
}