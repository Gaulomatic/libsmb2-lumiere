/*
 * Part of Lumière's changes to libsmb2 (2026-12-27); LGPL 2.1 or later, like the library.
 *
 * libsmb2 looks a password up in the file that the environment variable NTLM_USER_FILE names, also in the middle of a
 * sign-in, and lets it replace the one it was given. Package.swift lets its getenv() end here instead: there is no
 * environment.
 */
#include <stdlib.h>

char *lumiere_smb2_no_environment(const char *name)
{
        (void)name;
        return NULL;
}
