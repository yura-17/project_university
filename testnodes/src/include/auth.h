
#ifndef SYSTEM_AUTH_H
#define SYSTEM_AUTH_H

#include "wrapper/include/server.h"
#include "src/include/types.h"

uint8 loginAccount();
uint8 logoutAccount();

uint8 registerAccount();
uint8 uuidExists();
uint8 phoneNumberExists();
uint8 emailAddressExists();

uint8 forgotAccount();

#endif
