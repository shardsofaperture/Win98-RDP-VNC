#include "win98rdp.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_error(char *error, size_t size, const char *message)
{
    if (size == 0) return;
    strncpy(error, message, size - 1);
    error[size - 1] = '\0';
}

static char *trim(char *text)
{
    char *end;
    while (*text != '\0' && isspace((unsigned char)*text)) ++text;
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) --end;
    *end = '\0';
    return text;
}

static int copy_value(char *dest, size_t size, const char *value)
{
    if (strlen(value) >= size) return 0;
    strcpy(dest, value);
    return 1;
}

static int parse_number(const char *text, unsigned long min_value,
                        unsigned long max_value, unsigned long *result)
{
    char *end;
    unsigned long value;
    if (*text == '\0' || *text == '-') return 0;
    value = strtoul(text, &end, 10);
    if (*end != '\0' || value < min_value || value > max_value) return 0;
    *result = value;
    return 1;
}

void config_defaults(Win98RdpConfig *config)
{
    memset(config, 0, sizeof(*config));
    config->ssh_port = 22;
    strcpy(config->ttermpro_path, "ttermpro.exe");
    strcpy(config->mstsc_path, "mstsc.exe");
    config->local_port = 3390;
    config->remote_port = 3389;
    config->tunnel_timeout_ms = 30000UL;
    config->desktop_width = 1024;
    config->desktop_height = 768;
    config->color_depth = 16;
}

static int assign_value(Win98RdpConfig *c, const char *key, const char *value,
                        char *error, size_t error_size)
{
    unsigned long number;
#define TEXT_KEY(name, field) if (strcmp(key, name) == 0) { \
    if (!copy_value(c->field, sizeof(c->field), value)) { \
        set_error(error, error_size, name " is too long"); return 0; } return 1; }
    TEXT_KEY("ssh_host", ssh_host)
    TEXT_KEY("ssh_username", ssh_user)
    TEXT_KEY("key_path", key_path)
    TEXT_KEY("ttermpro_path", ttermpro_path)
    TEXT_KEY("teraterm_ini", teraterm_ini)
    TEXT_KEY("mstsc_path", mstsc_path)
    TEXT_KEY("remote_host", remote_host)
    TEXT_KEY("rdp_file", rdp_file)
#undef TEXT_KEY
#define PORT_KEY(name, field) if (strcmp(key, name) == 0) { \
    if (!parse_number(value, 1, 65535, &number)) { \
        set_error(error, error_size, "invalid " name); return 0; } \
    c->field = (unsigned short)number; return 1; }
    PORT_KEY("ssh_port", ssh_port)
    PORT_KEY("local_port", local_port)
    PORT_KEY("remote_port", remote_port)
#undef PORT_KEY
    if (strcmp(key, "tunnel_timeout_ms") == 0) {
        if (!parse_number(value, 1, 3600000UL, &number)) {
            set_error(error, error_size, "invalid tunnel_timeout_ms"); return 0;
        }
        c->tunnel_timeout_ms = number; return 1;
    }
#define SIZE_KEY(name, field, low, high) if (strcmp(key, name) == 0) { \
    if (!parse_number(value, low, high, &number)) { \
        set_error(error, error_size, "invalid " name); return 0; } \
    c->field = (unsigned int)number; return 1; }
    SIZE_KEY("desktop_width", desktop_width, 200, 4096)
    SIZE_KEY("desktop_height", desktop_height, 200, 4096)
    SIZE_KEY("color_depth", color_depth, 8, 32)
#undef SIZE_KEY
    set_error(error, error_size, "unknown configuration key");
    return 0;
}

int config_load(const char *path, Win98RdpConfig *config,
                char *error, size_t error_size)
{
    FILE *file;
    char line[1024];
    unsigned long line_number = 0;
    file = fopen(path, "r");
    if (file == NULL) { set_error(error, error_size, "cannot open configuration file"); return 0; }
    config_defaults(config);
    while (fgets(line, sizeof(line), file) != NULL) {
        char *key;
        char *value;
        char *equals;
        ++line_number;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            fclose(file); set_error(error, error_size, "configuration line is too long"); return 0;
        }
        key = trim(line);
        if (*key == '\0' || *key == ';' || *key == '#') continue;
        if (*key == '[') continue;
        equals = strchr(key, '=');
        if (equals == NULL) { fclose(file); set_error(error, error_size, "configuration line needs '='"); return 0; }
        *equals = '\0';
        value = trim(equals + 1);
        key = trim(key);
        if (!assign_value(config, key, value, error, error_size)) { fclose(file); return 0; }
    }
    if (ferror(file)) { fclose(file); set_error(error, error_size, "error reading configuration file"); return 0; }
    fclose(file);
    if (config->ssh_host[0] == '\0' || config->ssh_user[0] == '\0' ||
        config->key_path[0] == '\0' || config->remote_host[0] == '\0') {
        set_error(error, error_size, "ssh_host, ssh_username, key_path, and remote_host are required"); return 0;
    }
    (void)line_number;
    return 1;
}

int deadline_expired(unsigned long start, unsigned long now,
                     unsigned long timeout)
{
    /* GetTickCount is 32 bits, including on hosts where unsigned long is not. */
    return ((now - start) & 0xFFFFFFFFUL) >= timeout;
}
