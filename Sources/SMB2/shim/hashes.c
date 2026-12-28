/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * The hash functions libsmb2 calls, over Apple's CommonCrypto. See README.md for the files they replace.
 */
#include "hmac-md5.h"
#include "md4.h"
#include "md5.h"
#include "sha.h"

int USHAReset(USHAContext *context, SHAversion version)
{
        if (version != SHA512) {
                return -1;
        }
        CC_SHA512_Init(&context->sha512);
        return 0;
}

int USHAInput(USHAContext *context, const uint8_t *bytes, size_t count)
{
        CC_SHA512_Update(&context->sha512, bytes, (CC_LONG)count);
        return 0;
}

int USHAResult(USHAContext *context, uint8_t digest[USHAMaxHashSize])
{
        CC_SHA512_Final(digest, &context->sha512);
        return 0;
}

int hmacReset(HMACContext *context, SHAversion version, const unsigned char *key, int length)
{
        if (version != SHA256 || length < 0) {
                return -1;
        }
        CCHmacInit(&context->hmac, kCCHmacAlgSHA256, key, (size_t)length);
        return 0;
}

int hmacInput(HMACContext *context, const unsigned char *bytes, int count)
{
        if (count < 0) {
                return -1;
        }
        CCHmacUpdate(&context->hmac, bytes, (size_t)count);
        return 0;
}

int hmacResult(HMACContext *context, uint8_t *digest)
{
        CCHmacFinal(&context->hmac, digest);
        return 0;
}

void MD4Init(MD4_CTX *context) { CC_MD4_Init(context); }

void MD4Update(MD4_CTX *context, unsigned char *bytes, unsigned int count) { CC_MD4_Update(context, bytes, count); }

void MD4Final(unsigned char digest[16], MD4_CTX *context) { CC_MD4_Final(digest, context); }

void MD5Init(struct MD5Context *context) { CC_MD5_Init(&context->md5); }

void MD5Update(struct MD5Context *context, unsigned char const *bytes, unsigned count)
{
        CC_MD5_Update(&context->md5, bytes, count);
}

void MD5Final(unsigned char digest[16], struct MD5Context *context) { CC_MD5_Final(digest, &context->md5); }

void smb2_hmac_md5(unsigned char *text, int text_len, unsigned char *key, unsigned int key_len, unsigned char *digest)
{
        CCHmac(kCCHmacAlgMD5, key, key_len, text, text_len < 0 ? 0 : (size_t)text_len, digest);
}
