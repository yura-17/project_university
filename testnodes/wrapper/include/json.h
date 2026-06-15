
#ifndef JSON_H
#define JSON_H

#include "lib/cjson/cJSON.h"
#include "wrapper/include/types.h"

static inline json* jsonParse(char* raw) {
	return cJSON_Parse(raw);
}

static inline json* jsonParseWithLength(char* raw, uint64 length) {
	return cJSON_ParseWithLength(raw, length);
}

static inline json* jsonCreate() {
	return cJSON_CreateObject();
}

static inline json* jsonCreateArray() {
	return cJSON_CreateArray();
}

static inline void jsonDestroy(json* root) {
	cJSON_Delete(root);
}

static inline uint32 jsonGetInt(json* root, char* key) {
	json* item = cJSON_GetObjectItem(root, key);
	if (!item) return 0;
	return item->valueint; 
}

static inline char* jsonGetValue(json* root, char* key) {
	json* item = cJSON_GetObjectItem(root, key);
	if (!item) return NULL;
	return item->valuestring;
}

static inline void jsonSetValue(json* root, char* key, char* value) {
	cJSON_AddStringToObject(root, key, value);
}

static inline void jsonSetValueArray(json* root, char* key, json* array) {
  cJSON_AddItemToObject(root, key, array);
}

static inline void jsonArrayAdd(json* array, json* item) {
	cJSON_AddItemToArray(array, item);
}

static inline char* jsonStringify(json* root) {
	return cJSON_PrintUnformatted(root);
}

static inline json* jsonString(char* string) {
	return cJSON_CreateString(string);
}

#endif
