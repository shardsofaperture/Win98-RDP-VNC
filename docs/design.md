# Win98 RDP Companion design

## Scope and flow

The companion is a small orchestration launcher. It reads `win98rdp.ini` from
the executable directory, starts one non-interactive Plink process, waits for
its loopback listener, starts Microsoft's unmodified RDP 5.2 client, and tears
down the exact Plink process handle returned by `CreateProcessA`.

The state sequence is **configuration → tunnel starting → tunnel ready → RDP
running → cleanup**. Every transition failure goes through cleanup. During
startup the launcher polls both the child handle and TCP port. While RDP runs,
`WaitForMultipleObjects` watches both children so an early tunnel exit is
reported rather than mistaken for a normal RDP close. It never enumerates
processes and never kills by executable name or PID search.

The generated RDP file points only to `127.0.0.1:<local_port>`. An explicitly
configured `rdp_file` is used unchanged. Plink receives `-batch -N`, an
explicit key, local forward, SSH port, and `user@host`; `-load` is included
only when a saved PuTTY session is configured. Each command argument uses the
Windows C-runtime quoting rules for quotes and trailing backslashes.

## Compatibility contract

* Production code is ANSI C in a conservative C89 subset and has `WinMain`, not
  `wWinMain`. All operating-system calls use `A` entry points.
* The oldest required platform is Windows 98 SE. Networking requests Winsock
  1.1 and uses only `socket`, `connect`, and the numeric loopback address.
* OS primitives (`CreateProcessA`, waits, `GetTickCount`, `Sleep`, and
  `TerminateProcess`) existed on Windows 98. Timeout subtraction is unsigned,
  so the 32-bit tick counter may wrap.
* No .NET, PowerShell, service, installer, Unicode API, or modern Visual C++
  runtime is required. A release should be statically linked with Visual C++ 6
  or Open Watcom.
* A successful host build is not Windows 98 validation. Only the physical VAIO
  run in the test plan can earn that claim.

## Threat and trust boundaries

The INI file, supplied RDP file, PuTTY key, saved session, Plink binary, RDP
binary, SSH host, and remote endpoint are administrator-controlled trusted
inputs. The launcher does not download, verify, or elevate them. Anyone able to
replace those files can execute code with the launcher's user privileges.

Argument boundaries are quoted, fixed buffers are length checked, numeric
values are range checked, Plink is non-interactive, and the listener is bound
through Plink's local-forward syntax without `-g` (loopback-only by default).
Host-key acceptance is deliberately delegated to PuTTY's existing saved host
key/session state; `-batch` makes an unknown or changed key fail closed rather
than presenting a hidden prompt. Private-key permissions and macOS FreeRDP
hardening remain deployment responsibilities. The TCP readiness probe proves a
listener accepted a connection, not that the ultimate RDP service is healthy.

## Explicitly deferred phases

Later proposals may address virtual-channel DLLs, clipboard integration, file
transfer, packaging/installers, or alternative RDP clients. None belongs in
the MVP, and each requires a separate design and security review.
