# Win98 RDP Companion

Win98 RDP Companion is a minimal native launcher designed to make an existing,
validated Windows 98-to-macOS RDP deployment repeatable. It owns one Tera Term SSH
tunnel, waits for its loopback forward, runs the unmodified Microsoft RDP 5.2
client, and then shuts down only that tunnel.

This source is **designed for Windows 98 SE but is not yet validated there**.
Physical VAIO acceptance is an explicit release gate. See [the design](docs/design.md),
[test plan](docs/test-plan.md), and [build instructions](BUILDING.md).

Field work should follow the [field-test checklist](docs/field-test-checklist.md)
and use the [results template](docs/test-results-template.md). Runtime binaries
must be acquired separately as described in [dependencies](docs/dependencies.md),
and v0.1.0 is governed by the [release checklist](docs/release-checklist.md).

The MVP intentionally contains no virtual-channel DLL, clipboard or file
transfer integration, installer, service, or replacement RDP client.

## SSH workflow

Tera Term with the TTSSH plug-in is the sole SSH backend for v0.1. The working
VAIO workflow uses `TTERMPRO.EXE`; users must supply its complete compatible
installation, not the executable without its matching TTSSH files. Exact Tera
Term and TTSSH versions must be recorded during physical testing, and no
untested version is endorsed. Initialize host-key trust manually with that same
installation, Windows user, and selected setup file after verifying the
fingerprint. Never use `/nosecuritywarning`. Setup files must not contain a
forwarding rule conflicting with the launcher's explicit loopback forward.

Tera Term, TTSSH, Microsoft RDP 5.2, private keys, and credentials are not
included in releases. Do not put passwords or key passphrases in the INI.
