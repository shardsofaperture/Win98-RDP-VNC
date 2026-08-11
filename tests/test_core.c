#include "win98rdp.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void write_config(const char *extra)
{
    FILE *f = fopen("tests/test.ini", "w");
    assert(f != NULL);
    fputs("[win98rdp]\nssh_host=example.test\nssh_port=2222\n"
          "ssh_username=user name\nkey_path=C:\\My Keys\\id key\n"
          "ttermpro_path=C:\\Tera Term\\ttermpro.exe\n"
          "teraterm_ini=C:\\Tera Term\\TERATERM.INI\n"
          "mstsc_path=C:\\RDP\\mstsc.exe\nlocal_port=3391\n"
          "remote_host=rdp.internal\nremote_port=3389\n"
          "tunnel_timeout_ms=1234\ndesktop_width=800\n"
          "desktop_height=600\ncolor_depth=16\n", f);
    if (extra != NULL) fputs(extra, f);
    fclose(f);
}

static void test_config(void)
{
    Win98RdpConfig c;
    char error[W98_ERROR_MAX];
    write_config(NULL);
    assert(config_load("tests/test.ini", &c, error, sizeof(error)));
    assert(strcmp(c.ttermpro_path, "C:\\Tera Term\\ttermpro.exe") == 0);
    assert(strcmp(c.teraterm_ini, "C:\\Tera Term\\TERATERM.INI") == 0);
    assert(c.ssh_port == 2222 && c.local_port == 3391);
    assert(c.tunnel_timeout_ms == 1234UL && c.desktop_width == 800);
    config_defaults(&c);
    assert(strcmp(c.ttermpro_path, "ttermpro.exe") == 0);
    assert(c.teraterm_ini[0] == '\0');
    remove("tests/test.ini");
}

static void test_obsolete_keys_rejected(void)
{
    Win98RdpConfig c;
    char error[W98_ERROR_MAX];
    write_config("plink_path=old.exe\n");
    assert(!config_load("tests/test.ini", &c, error, sizeof(error)));
    assert(strcmp(error, "unknown configuration key") == 0);
    write_config("putty_session=old\n");
    assert(!config_load("tests/test.ini", &c, error, sizeof(error)));
    remove("tests/test.ini");
}

static void test_arguments(void)
{
    Win98RdpConfig c;
    char command[W98_COMMAND_MAX], error[W98_ERROR_MAX], quoted[128];
    config_defaults(&c);
    strcpy(c.ssh_host, "host"); strcpy(c.ssh_user, "user name");
    strcpy(c.key_path, "C:\\keys with spaces\\key file");
    strcpy(c.remote_host, "10.0.0.1");
    strcpy(c.ttermpro_path, "C:\\Tera Term\\ttermpro.exe");
    assert(build_teraterm_command(&c, command, sizeof(command), error, sizeof(error)));
    assert(strcmp(command, "\"C:\\Tera Term\\ttermpro.exe\" \"host:22\" \"/ssh\" \"/2\" \"/auth=publickey\" \"/user=user name\" \"/keyfile=C:\\keys with spaces\\key file\" \"/ssh-L127.0.0.1:3390:10.0.0.1:3389\" \"/ssh-N\" \"/I\" \"/AUTOWINCLOSE=on\"") == 0);
    assert(strstr(command, "/F=") == NULL);
    strcpy(c.teraterm_ini, "C:\\Tera Term\\custom setup.ini");
    assert(build_teraterm_command(&c, command, sizeof(command), error, sizeof(error)));
    assert(strstr(command, "\"/F=C:\\Tera Term\\custom setup.ini\"") != NULL);
    assert(strstr(command, "nosecuritywarning") == NULL);
    assert(quote_windows_arg("ends\\", quoted, sizeof(quoted)));
    assert(strcmp(quoted, "\"ends\\\\\"") == 0);
    assert(quote_windows_arg("a\\\"b", quoted, sizeof(quoted)));
    assert(strcmp(quoted, "\"a\\\\\\\"b\"") == 0);
}

static void test_timeout_wraparound(void)
{
    assert(!deadline_expired(100UL, 109UL, 10UL));
    assert(deadline_expired(100UL, 110UL, 10UL));
    assert(!deadline_expired(0xFFFFFFF0UL, 0xFFFFFFF5UL, 20UL));
    assert(!deadline_expired(0xFFFFFFF0UL, 3UL, 20UL));
    assert(deadline_expired(0xFFFFFFF0UL, 4UL, 20UL));
}

int main(void)
{
    test_config(); test_obsolete_keys_rejected(); test_arguments();
    test_timeout_wraparound();
    puts("all core tests passed");
    return 0;
}
