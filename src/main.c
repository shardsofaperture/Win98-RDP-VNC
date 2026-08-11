#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <string.h>

#include "win98rdp.h"

static void show_error(const char *message)
{
    MessageBoxA(NULL, message, "Win98 RDP Companion", MB_OK | MB_ICONERROR);
}

static int beside_executable(const char *name, char *path, size_t size)
{
    DWORD length = GetModuleFileNameA(NULL, path, (DWORD)size);
    char *slash;
    if (length == 0 || length >= size) return 0;
    slash = strrchr(path, '\\');
    if (slash == NULL) return 0;
    slash[1] = '\0';
    if (strlen(path) + strlen(name) >= size) return 0;
    strcat(path, name);
    return 1;
}

static int file_exists(const char *path)
{
    DWORD attributes = GetFileAttributesA(path);
    return attributes != 0xFFFFFFFFUL && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

static int port_ready(unsigned short port)
{
    SOCKET socket_handle;
    struct sockaddr_in address;
    int result;
    socket_handle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socket_handle == INVALID_SOCKET) return 0;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");
    result = connect(socket_handle, (struct sockaddr *)&address, sizeof(address));
    closesocket(socket_handle);
    return result == 0;
}

static int port_available(unsigned short port)
{
    SOCKET socket_handle;
    struct sockaddr_in address;
    int result;
    socket_handle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socket_handle == INVALID_SOCKET) return 0;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");
    result = bind(socket_handle, (struct sockaddr *)&address, sizeof(address));
    closesocket(socket_handle);
    return result == 0;
}

static int write_rdp(const char *path, const Win98RdpConfig *c)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) return 0;
    fprintf(file, "screen mode id:i:1\n");
    fprintf(file, "desktopwidth:i:%u\n", c->desktop_width);
    fprintf(file, "desktopheight:i:%u\n", c->desktop_height);
    fprintf(file, "session bpp:i:%u\n", c->color_depth);
    fprintf(file, "full address:s:127.0.0.1:%u\n", (unsigned int)c->local_port);
    fprintf(file, "redirectclipboard:i:0\nredirectdrives:i:0\n");
    if (fclose(file) != 0) return 0;
    return 1;
}

static void stop_owned_process(HANDLE process)
{
    if (WaitForSingleObject(process, 0) == WAIT_TIMEOUT) {
        TerminateProcess(process, 1);
        WaitForSingleObject(process, 5000);
    }
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show)
{
    Win98RdpConfig config;
    char ini[W98_PATH_MAX], generated[W98_PATH_MAX], error[W98_ERROR_MAX];
    char teraterm_command[W98_COMMAND_MAX], mstsc_command[W98_PATH_MAX * 4];
    char quoted_rdp[W98_PATH_MAX * 2 + 4];
    STARTUPINFOA startup;
    PROCESS_INFORMATION teraterm, mstsc;
    WSADATA winsock;
    DWORD started, wait_result;
    HANDLE processes[2];
    const char *rdp_path;
    int result = 1;
    (void)instance; (void)previous; (void)command_line; (void)show;
    memset(&teraterm, 0, sizeof(teraterm)); memset(&mstsc, 0, sizeof(mstsc));
    if (!beside_executable("win98rdp.ini", ini, sizeof(ini))) { show_error("Cannot locate win98rdp.ini beside the launcher."); return 1; }
    if (!config_load(ini, &config, error, sizeof(error))) { show_error(error); return 1; }
    if (!file_exists(config.ttermpro_path)) { show_error("Configured TTERMPRO.EXE was not found."); return 1; }
    if (!file_exists(config.mstsc_path)) { show_error("Configured mstsc.exe was not found."); return 1; }
    if (!file_exists(config.key_path)) { show_error("Configured TTSSH private-key file was not found."); return 1; }
    if (config.teraterm_ini[0] != '\0' && !file_exists(config.teraterm_ini)) { show_error("Configured Tera Term setup file was not found."); return 1; }
    if (!build_teraterm_command(&config, teraterm_command, sizeof(teraterm_command), error, sizeof(error))) { show_error(error); return 1; }
    if (WSAStartup(MAKEWORD(1, 1), &winsock) != 0) { show_error("Winsock 1.1 initialization failed."); return 1; }
    if (!port_available(config.local_port)) { show_error("Configured local port is already in use; Tera Term was not started."); WSACleanup(); return 1; }
    memset(&startup, 0, sizeof(startup)); startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESHOWWINDOW; startup.wShowWindow = SW_SHOW;
    if (!CreateProcessA(config.ttermpro_path, teraterm_command, NULL, NULL, FALSE,
                        0, NULL, NULL, &startup, &teraterm)) {
        show_error("Failed to start Tera Term. Check its path and configuration."); WSACleanup(); return 1;
    }
    CloseHandle(teraterm.hThread);
    started = GetTickCount();
    for (;;) {
        if (WaitForSingleObject(teraterm.hProcess, 0) != WAIT_TIMEOUT) { show_error("Tera Term exited unexpectedly during tunnel startup."); WSACleanup(); goto cleanup; }
        if (port_ready(config.local_port)) break;
        if (deadline_expired(started, GetTickCount(), config.tunnel_timeout_ms)) { show_error("Timed out waiting for the local SSH tunnel port."); WSACleanup(); goto cleanup; }
        Sleep(100);
    }
    WSACleanup();
    if (config.rdp_file[0] != '\0') rdp_path = config.rdp_file;
    else {
        if (!beside_executable("win98rdp-generated.rdp", generated, sizeof(generated)) || !write_rdp(generated, &config)) { show_error("Could not create the generated RDP file."); goto cleanup; }
        rdp_path = generated;
    }
    if (!file_exists(rdp_path)) { show_error("Configured RDP file was not found."); goto cleanup; }
    if (!quote_windows_arg(config.mstsc_path, mstsc_command, sizeof(mstsc_command)) ||
        !quote_windows_arg(rdp_path, quoted_rdp, sizeof(quoted_rdp)) ||
        strlen(mstsc_command) + strlen(quoted_rdp) + 2 > sizeof(mstsc_command)) {
        show_error("RDP command line is too long."); goto cleanup;
    }
    strcat(mstsc_command, " "); strcat(mstsc_command, quoted_rdp);
    memset(&startup, 0, sizeof(startup)); startup.cb = sizeof(startup);
    if (!CreateProcessA(config.mstsc_path, mstsc_command, NULL, NULL, FALSE, 0,
                        NULL, NULL, &startup, &mstsc)) { show_error("Failed to launch Microsoft RDP 5.2."); goto cleanup; }
    CloseHandle(mstsc.hThread);
    processes[0] = mstsc.hProcess; processes[1] = teraterm.hProcess;
    wait_result = WaitForMultipleObjects(2, processes, FALSE, INFINITE);
    if (wait_result == WAIT_OBJECT_0 + 1) {
        show_error("Tera Term exited unexpectedly while RDP was running.");
        if (WaitForSingleObject(mstsc.hProcess, 0) == WAIT_TIMEOUT) TerminateProcess(mstsc.hProcess, 1);
    } else if (wait_result != WAIT_OBJECT_0) show_error("Failed while waiting for the RDP client.");
    else result = 0;
    CloseHandle(mstsc.hProcess);
cleanup:
    stop_owned_process(teraterm.hProcess);
    CloseHandle(teraterm.hProcess);
    return result;
}
