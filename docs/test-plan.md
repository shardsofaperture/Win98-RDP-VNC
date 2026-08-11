# Test plan

## Automated host checks

`make test` builds portable parsing/command/timeout code as strict C89. Run it
with every available host C compiler. Tests cover defaults and INI values,
spaces/backslashes/quotes in arguments, and timeout boundaries including the
Windows 32-bit tick wrap. Cleanup ownership is reviewed structurally: only the
`PROCESS_INFORMATION.hProcess` returned by the launcher's own `CreateProcessA`
is passed to `stop_owned_process`; there is no process enumeration or name-based
termination.

## Windows build checks

Build both configurations below. Inspect imports with the compiler's object
tools and reject Unicode or post-Windows-98 API imports. On a disposable modern
Windows VM, exercise missing INI, key, Tera Term, mstsc and RDP files; malformed
numbers; invalid credentials; unknown host key in batch mode; occupied local
port; tunnel timeout; early Tera Term exit; RDP launch failure; normal RDP exit; and
tunnel loss during RDP. In every case, keep a separately started Tera Term process
running and confirm it survives.

## Physical VAIO acceptance gate

On the Windows 98 SE VAIO, install the known RDP 5.2 and Tera Term + TTSSH versions,
pre-cache the macOS SSH host key, and use a least-privilege key. Verify the
validated macOS FreeRDP endpoint manually first. Then repeat the VM matrix,
including paths with spaces, a tick-wrap/long-running session where practical,
screen dimensions and color depth, clean shutdown, and 20 repeated runs.
Capture executable hashes, exact tool versions, INI (with secrets removed),
screenshots, packet/listener observations, and results. Until this gate passes,
all documentation must say “designed for Windows 98,” never “validated.”

Use the detailed [field-test checklist](field-test-checklist.md) for execution
and a copy of the [test-results template](test-results-template.md) for evidence.
The [v0.1.0 release checklist](release-checklist.md) summarizes the mandatory
release scenarios without replacing this full acceptance matrix.

Use the same complete Tera Term + TTSSH installation, Windows user, and selected
setup file to initialize host-key trust manually after verifying the fingerprint.
Never use `/nosecuritywarning`. Record the exact Tera Term and TTSSH versions;
do not endorse a version until tested. Every success and failure case must leave
an unrelated manually started Tera Term session running.
