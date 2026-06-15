
#ifndef CYPHER_H
#define CYPHER_H

#include <string.h>
#include <sys/random.h>
#include "lib/cypher/sha256.h"
#include "wrapper/include/types.h"

typedef SHA256_CTX sha256;

static inline void hash32Bytes(const uint8* dest, const uint8* src);
static inline void salt32Bytes(const uint8* dest);

static inline void hash32Bytes(const uint8* dest, const uint8* src) {
  uint8 hash[32];
  sha256 hasher;
  
  sha256_init(&hasher);
  sha256_update(&hasher, (BYTE*)src, strlen((char*)src));
  sha256_final(&hasher, (BYTE*)hash);
  
  memcpy((void*)dest, (void*)hash, 32);
}

static inline void salt32Bytes(const uint8* dest) {
  //getrandom(dest, 32, 0);
  arc4random_buf((char*)dest, 32);
}
/*

int crypto_verify16(const uint8_t a[16], const uint8_t b[16]);
int crypto_verify32(const uint8_t a[32], const uint8_t b[32]);
int crypto_verify64(const uint8_t a[64], const uint8_t b[64]);

*/

#endif
