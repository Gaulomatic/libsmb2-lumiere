/*
 * The part of libsmb2's interface that Lumière uses: signing in to a server and listing its shares.
 *
 * Copied from libsmb2's smb2/libsmb2.h, smb2/libsmb2-raw.h, and smb2/libsmb2-share-enum.h,
 * Copyright (C) 2016 and 2018 by Ronnie Sahlberg <ronniesahlberg@gmail.com>, LGPL 2.1 or later. The full headers are
 * not exposed. shim/interface-check.c lets the compiler compare the functions here with the originals.
 */
#ifndef LUMIERE_SMB2_H
#define LUMIERE_SMB2_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct smb2_context;

/* status: 0, -errno, or for a share listing the server's positive WERROR. */
typedef void (*smb2_command_cb)(struct smb2_context *smb2, int status, void *command_data, void *cb_data);

#ifndef LUMIERE_SMB2_CHECKS_FUNCTIONS_ONLY

/* How to sign in; the values of libsmb2's enum smb2_sec that are used here. */
enum { SMB2_SEC_NTLMSSP = 1 };

/* What a listing carries for each share; level 1 has the name, the type, and the comment. */
enum smb2_share_info_level { SMB2_SHARE_INFO_1 = 1 };

/* The low two bits of a share's type; 0x80000000 marks an administrative share. */
#define SMB2_SHARE_TYPE_MASK 3u
#define SMB2_SHARE_TYPE_DISKTREE 0u
#define SMB2_SHARE_TYPE_HIDDEN 0x80000000u

struct smb2_share_info_1 {
        char *netname;
        uint32_t type;
        char *remark;
};

struct smb2_share_enum_reply {
        uint32_t level;
        uint32_t entries_read;
        uint32_t total_entries;
        union {
                struct smb2_share_info_1 *info_1;
        } share_info;
};

#endif

/* Presets the user with the macOS account's name: always set the user. */
struct smb2_context *smb2_init_context(void);
/* Closes the connection; callbacks that are still waiting run now. */
void smb2_destroy_context(struct smb2_context *smb2);

void smb2_set_authentication(struct smb2_context *smb2, int val);
void smb2_set_user(struct smb2_context *smb2, const char *user);
void smb2_set_password(struct smb2_context *smb2, const char *password);
void smb2_set_domain(struct smb2_context *smb2, const char *domain);

/* Resolves the name before it returns, which can block. */
int smb2_connect_share_async(struct smb2_context *smb2, const char *server, const char *share, const char *user,
                             smb2_command_cb cb, void *cb_data);
/* Needs a connection to IPC$. The reply is a struct smb2_share_enum_reply, to be freed with smb2_free_data(). */
int smb2_share_enum_async(struct smb2_context *smb2, enum smb2_share_info_level level, smb2_command_cb cb,
                          void *cb_data);
void smb2_free_data(struct smb2_context *smb2, void *ptr);

/* The sockets to poll: several while addresses are tried side by side. */
const int *smb2_get_fds(struct smb2_context *smb2, size_t *fd_count, int *timeout);
/* POLLIN is part of the answer once the connection stands, and only POLLOUT before. */
int smb2_which_events(struct smb2_context *smb2);
int smb2_service_fd(struct smb2_context *smb2, int fd, int revents);

const char *smb2_get_error(struct smb2_context *smb2);
/* The server's NT status behind the last error; 0 when the server sent none. */
int smb2_get_nterror(struct smb2_context *smb2);

#ifdef __cplusplus
}
#endif

#endif
