#include "win98rdp.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_config(void)
{
    Win98RdpConfig c;
    char error[W98_ERROR_MAX];
    FILE *f = fopen("tests/test.ini", "w");
    assert(f != NULL);
    fputs("[win98rdp]\nssh_host=example.test\nssh_port=2222\n"
          "ssh_username=user name\nkey_path=C:\\My Keys\\id.ppk\n"
          "putty_session=Legacy Mac\nplink_path=C:\\Putty\\plink.exe\n"
          "mstsc_path=C:\\RDP\\mstsc.exe\nlocal_port=3391\n"
          "remote_host=rdp.internal\nremote_port=3389\n"
          "tunnel_timeout_ms=1234\ndesktop_width=800\n"
          "desktop_height=600\ncolor_depth=16\n", f);
    fclose(f);
    assert(config_load("tests/test.ini", &c, error, sizeof(error)));
    assert(strcmp(c.ssh_host, "example.test") == 0);
    assert(c.ssh_port == 2222 && c.local_port == 3391);
    assert(c.tunnel_timeout_ms == 1234UL && c.desktop_width == 800);
    remove("tests/test.ini");
}

static void test_arguments(void)
{
    Win98RdpConfig c;
    char command[W98_COMMAND_MAX], error[W98_ERROR_MAX], quoted[128];
    config_defaults(&c);
    strcpy(c.ssh_host, "host"); strcpy(c.ssh_user, "user name");
    strcpy(c.key_path, "C:\\keys with spaces\\key.ppk");
    strcpy(c.remote_host, "10.0.0.1"); strcpy(c.putty_session, "saved session");
    assert(build_plink_command(&c, command, sizeof(command), error, sizeof(error)));
    assert(strstr(command, "\"C:\\keys with spaces\\key.ppk\"") != NULL);
    assert(strstr(command, "\"user name@host\"") != NULL);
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
    /* On 32-bit Windows unsigned long wraps; model that wrap explicitly. */
    assert(!deadline_expired(0xFFFFFFF0UL, 3UL, 20UL));
    assert(deadline_expired(0xFFFFFFF0UL, 4UL, 20UL));
}

int main(void)
{
    test_config(); test_arguments(); test_timeout_wraparound();
    puts("all core tests passed");
    return 0;
}
