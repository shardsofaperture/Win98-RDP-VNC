# Win98 RDP Companion design

## Scope and flow

The launcher reads `win98rdp.ini`, verifies the configured loopback port is free,
starts one `TTERMPRO.EXE` with the TTSSH plug-in, waits for its listener, starts
Microsoft RDP 5.2, and finally stops only the exact Tera Term process represented
by the `PROCESS_INFORMATION.hProcess` returned by `CreateProcessA`. It never
enumerates or terminates other Tera Term processes.

The generated RDP file targets `127.0.0.1:<local_port>`. The Tera Term command
uses `<host>:<ssh_port> /ssh /2 /auth=publickey /user=... /keyfile=...`, the
explicit `/ssh-L127.0.0.1:<local_port>:<remote_host>:<remote_port>` forward,
`/ssh-N`, `/I`, and `/AUTOWINCLOSE=on`. `/F=` is added only for a nonempty
`teraterm_ini`. Every argument is safely quoted. `/I` keeps unexpected TTSSH
authentication and host-key dialogs accessible; invisible mode is not used.
The launcher never uses `/nosecuritywarning` and never supplies a password or
private-key passphrase. It does not depend on `DefaultForwarding`.

Winsock 1.1 is initialized before launch. A loopback `bind` detects a collision
before Tera Term or RDP starts. Once launched, the state sequence is **tunnel
starting → tunnel ready → RDP running → cleanup**. Startup polls both the owned
process and port with wrap-safe timeout arithmetic. `WaitForMultipleObjects`
monitors Tera Term while RDP runs. Timeout, early tunnel exit, RDP launch
failure, tunnel loss, and normal RDP exit all clean up the owned child.

## Compatibility and trust boundaries

Production code uses conservative C89, ANSI Win32 APIs, `WinMain`, Winsock 1.1,
and `wsock32.lib`. It introduces no runtime dependency beyond the externally
supplied complete Tera Term + TTSSH installation and Microsoft RDP 5.2. Host
builds do not establish VC6 or Windows 98 compatibility; the project remains
**designed for Windows 98**, not validated, until the physical VAIO gate passes.

The configuration, setup file, private key, executables, SSH host, and remote
endpoint are trusted administrator inputs. Host-key trust must be initialized
manually with the same Tera Term installation, Windows user, and setup file,
after verifying the fingerprint. A selected setup file must not contain a
forwarding rule that conflicts with the command-line rule.

## Explicitly deferred phases

Virtual channels, clipboard integration, file transfer, installers, services,
and alternative RDP clients remain outside v0.1.
