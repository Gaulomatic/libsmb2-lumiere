/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * Replaces libsmb2's lib/sha.h and the files behind it (sha1.c, sha224-256.c, sha384-512.c, usha.c, hmac.c), which
 * carry no license text: the same functions over Apple's CommonCrypto. Only what libsmb2 calls is here: SHA-512 for
 * the preauthentication hash, and HMAC-SHA256 for signing and the keys.
 */
#ifndef LUMIERE_SMB2_SHA_H
#define LUMIERE_SMB2_SHA_H

#include <CommonCrypto/CommonDigest.h>
#include <CommonCrypto/CommonHMAC.h>
#include <stddef.h>
#include <stdint.h>

enum { USHAMaxHashSize = CC_SHA512_DIGEST_LENGTH };

typedef enum SHAversion { SHA256, SHA512 } SHAversion;

typedef struct { CC_SHA512_CTX sha512; } USHAContext;
typedef struct { CCHmacContext hmac; } HMACContext;

/* Each answers 0, or -1 for another hash than the one named. */
int USHAReset(USHAContext *context, SHAversion version);                                      /* SHA512 only */
int USHAInput(USHAContext *context, const uint8_t *bytes, size_t count);
int USHAResult(USHAContext *context, uint8_t digest[USHAMaxHashSize]);
int hmacReset(HMACContext *context, SHAversion version, const unsigned char *key, int length); /* SHA256 only */
int hmacInput(HMACContext *context, const unsigned char *bytes, int count);
int hmacResult(HMACContext *context, uint8_t *digest);

#endif
