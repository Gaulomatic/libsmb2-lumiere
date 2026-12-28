/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * Replaces libsmb2's md5.h and md5.c with CommonCrypto. NTLM needs MD5; it protects nothing else here.
 */
#ifndef LUMIERE_SMB2_MD5_H
#define LUMIERE_SMB2_MD5_H

#include <CommonCrypto/CommonDigest.h>

#define md5byte unsigned char

struct MD5Context { CC_MD5_CTX md5; };

void MD5Init(struct MD5Context *context);
void MD5Update(struct MD5Context *context, unsigned char const *bytes, unsigned count);
void MD5Final(unsigned char digest[16], struct MD5Context *context);

#endif
