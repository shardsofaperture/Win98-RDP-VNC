#ifndef WIN98RDP_H
#define WIN98RDP_H

#include <stddef.h>

#define W98_PATH_MAX 260
#define W98_HOST_MAX 256
#define W98_USER_MAX 128
#define W98_SESSION_MAX 128
#define W98_ERROR_MAX 256
#define W98_COMMAND_MAX 2048

typedef struct Win98RdpConfig {
    char ssh_host[W98_HOST_MAX];
    unsigned short ssh_port;
    char ssh_user[W98_USER_MAX];
    char key_path[W98_PATH_MAX];
    char putty_session[W98_SESSION_MAX];
    char plink_path[W98_PATH_MAX];
    char mstsc_path[W98_PATH_MAX];
    unsigned short local_port;
    char remote_host[W98_HOST_MAX];
    unsigned short remote_port;
    unsigned long tunnel_timeout_ms;
    unsigned int desktop_width;
    unsigned int desktop_height;
    unsigned int color_depth;
    char rdp_file[W98_PATH_MAX];
} Win98RdpConfig;

void config_defaults(Win98RdpConfig *config);
int config_load(const char *path, Win98RdpConfig *config,
                char *error, size_t error_size);
int quote_windows_arg(const char *arg, char *output, size_t output_size);
int build_plink_command(const Win98RdpConfig *config, char *output,
                        size_t output_size, char *error, size_t error_size);
int deadline_expired(unsigned long start, unsigned long now,
                     unsigned long timeout);

#endif
