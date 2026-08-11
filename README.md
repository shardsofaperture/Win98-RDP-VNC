# Win98 RDP Companion

Win98 RDP Companion is a minimal native launcher designed to make an existing,
validated Windows 98-to-macOS RDP deployment repeatable. It owns one Plink SSH
tunnel, waits for its loopback forward, runs the unmodified Microsoft RDP 5.2
client, and then shuts down only that tunnel.

This source is **designed for Windows 98 SE but is not yet validated there**.
Physical VAIO acceptance is an explicit release gate. See [the design](docs/design.md),
[test plan](docs/test-plan.md), and [build instructions](BUILDING.md).

The MVP intentionally contains no virtual-channel DLL, clipboard or file
transfer integration, installer, service, or replacement RDP client.
