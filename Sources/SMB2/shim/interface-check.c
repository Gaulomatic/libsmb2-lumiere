/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * Holds no code: it declares every function of include/SMB2Listing.h a second time, so a declaration that no longer
 * fits libsmb2's own headers after an update stops the build.
 */
#include <stddef.h>
#include <stdint.h>
#include <sys/time.h>

#include "smb2.h"
#include "libsmb2.h"
#include "libsmb2-raw.h"
#include "libsmb2-share-enum.h"

_Static_assert(SMB2_SEC_NTLMSSP == 1, "SMB2Listing.h: SMB2_SEC_NTLMSSP");
_Static_assert(SMB2_SHARE_INFO_1 == 1, "SMB2Listing.h: SMB2_SHARE_INFO_1");
_Static_assert(SMB2_SHARE_TYPE_DISKTREE == 0 && SMB2_SHARE_TYPE_HIDDEN == 0x80000000, "SMB2Listing.h: the share types");
_Static_assert(sizeof(struct smb2_share_info_1) == 24 && offsetof(struct smb2_share_info_1, type) == 8
                       && offsetof(struct smb2_share_info_1, remark) == 16,
               "SMB2Listing.h: smb2_share_info_1");
_Static_assert(offsetof(struct smb2_share_enum_reply, entries_read) == 4
                       && offsetof(struct smb2_share_enum_reply, share_info) == 16,
               "SMB2Listing.h: smb2_share_enum_reply");

#define LUMIERE_SMB2_CHECKS_FUNCTIONS_ONLY 1
#include "../include/SMB2Listing.h"
