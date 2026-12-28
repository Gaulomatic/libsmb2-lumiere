/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * Replaces libsmb2's hmac-md5.h and hmac-md5.c, which carry no license text, with CommonCrypto.
 */
#ifndef LUMIERE_SMB2_HMAC_MD5_H
#define LUMIERE_SMB2_HMAC_MD5_H

void smb2_hmac_md5(unsigned char *text, int text_len, unsigned char *key, unsigned int key_len, unsigned char *digest);

#endif
