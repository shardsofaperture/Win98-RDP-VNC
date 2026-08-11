#include "win98rdp.h"

#include <stdio.h>
#include <string.h>

int quote_windows_arg(const char *arg, char *out, size_t size)
{
    size_t used = 0;
    unsigned int slashes = 0;
#define PUT(ch) do { if (used + 1 >= size) return 0; out[used++] = (ch); } while (0)
    PUT('"');
    while (*arg != '\0') {
        if (*arg == '\\') { ++slashes; ++arg; continue; }
        if (*arg == '"') {
            while (slashes-- > 0) { PUT('\\'); PUT('\\'); }
            PUT('\\'); PUT('"'); ++arg; slashes = 0; continue;
        }
        while (slashes > 0) { PUT('\\'); --slashes; }
        PUT(*arg++);
    }
    while (slashes-- > 0) { PUT('\\'); PUT('\\'); }
    PUT('"');
    out[used] = '\0';
#undef PUT
    return 1;
}

static int append_arg(char *command, size_t size, const char *arg)
{
    char quoted[W98_PATH_MAX * 2 + 4];
    size_t length = strlen(command);
    if (!quote_windows_arg(arg, quoted, sizeof(quoted))) return 0;
    if (length + strlen(quoted) + 2 > size) return 0;
    if (length != 0) strcat(command, " ");
    strcat(command, quoted);
    return 1;
}

int build_plink_command(const Win98RdpConfig *c, char *out, size_t size,
                        char *error, size_t error_size)
{
    char port[16];
    char forward[W98_HOST_MAX + 32];
    char destination[W98_HOST_MAX + W98_USER_MAX + 2];
    out[0] = '\0';
    sprintf(port, "%u", (unsigned int)c->ssh_port);
    sprintf(forward, "%u:%s:%u", (unsigned int)c->local_port,
            c->remote_host, (unsigned int)c->remote_port);
    sprintf(destination, "%s@%s", c->ssh_user, c->ssh_host);
#define ADD(value) if (!append_arg(out, size, value)) goto too_long
    ADD(c->plink_path); ADD("-batch"); ADD("-N"); ADD("-P"); ADD(port);
    if (c->putty_session[0] != '\0') { ADD("-load"); ADD(c->putty_session); }
    ADD("-i"); ADD(c->key_path); ADD("-L"); ADD(forward); ADD(destination);
#undef ADD
    return 1;
too_long:
    if (error_size != 0) { strncpy(error, "Plink command line is too long", error_size - 1); error[error_size - 1] = '\0'; }
    return 0;
}
