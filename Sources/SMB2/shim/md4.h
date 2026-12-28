/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * Replaces libsmb2's md4.h and md4c.c (RSA Data Security license) with CommonCrypto. NTLM needs MD4; it protects
 * nothing else here.
 */
#ifndef LUMIERE_SMB2_MD4_H
#define LUMIERE_SMB2_MD4_H

#include <CommonCrypto/CommonDigest.h>

typedef CC_MD4_CTX MD4_CTX;

void MD4Init(MD4_CTX *context);
void MD4Update(MD4_CTX *context, unsigned char *bytes, unsigned int count);
void MD4Final(unsigned char digest[16], MD4_CTX *context);

#endif
