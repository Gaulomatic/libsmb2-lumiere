# libsmb2 for Lumière

This is the source of `SMB2.framework`, which the Mac app [Lumière](https://lumiereapp.de) ships. The app lists the
shares of an SMB server with it. It is a Swift package with a part of
[libsmb2](https://github.com/sahlberg/libsmb2) by Ronnie Sahlberg and the libsmb2 contributors.

| | |
|---|---|
| Version | libsmb2 commit `0419cccec95ecaaf54e43e1840d3b00c562151dc` (2026-12-24), after the release 7.0.0 |
| License | LGPL 2.1 or later (`COPYING`, `LICENCE-LGPL-2.1.txt`) |

The source is published here because the license asks for it. For libsmb2 itself, its problems, and its newest version,
go to the original project.

## Building and Replacing the Library

The package needs Xcode with Swift 6.4. The product `SMB2` is a dynamic library. The app loads it from
`Lumiere.app/Contents/Frameworks/SMB2.framework`, so you can replace it there with your own build. The app must be
signed again after that.

## What Is Here

- `Sources/SMB2/libsmb2`: the files of libsmb2 that listing needs, **unchanged**.
- `Sources/SMB2/shim`: Lumière's own part, under libsmb2's license. `hashes.c` and its headers put Apple's CommonCrypto
  in the place of libsmb2's hash code. `environment.c` keeps libsmb2 from reading `NTLM_USER_FILE`, whose passwords
  would replace the one the app gives (`getenv` is redirected in `Package.swift`). `interface-check.c` stops the build when `SMB2Listing.h` no longer fits.
- `Sources/SMB2/include`: `SMB2Listing.h`, the only header the app sees, with the functions listing needs.

Left out of `lib/`:

| Files | Why |
|---|---|
| `sha.h`, `sha-private.h`, `sha1.c`, `sha224-256.c`, `sha384-512.c`, `usha.c`, `hmac.c`, `hmac-md5.*` | they carry no license text; replaced by the shim |
| `md4.h`, `md4c.c` | RSA Data Security license with a notice of its own; replaced by the shim |
| `md5.*`, `aes_reference.*` | replaced by CommonCrypto |
| `sync.c`, `quic.c`, `smbdirect.c`, `krb5-wrapper.*`, `dreamcast/`, `ps2/`, build files | not needed |

`libdcerpc/` is not needed either: libsmb2 lists shares on its own (`lib/smb2-share-enum.c`).
`include/smb2/smb2-ioctl.h` and `include/portable-endian.h` carry their own free terms in the file.
