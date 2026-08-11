# Contributor guidance

Keep the launcher compatible with Windows 98 SE, Visual C++ 6, and Open Watcom.
Production code must use C89-era syntax and ANSI Win32/Winsock 1.1 APIs. Do not
state that the launcher is validated on Windows 98 until it has run on the
physical VAIO described in `docs/test-plan.md`.

The first release is deliberately limited to process orchestration. Do not add
virtual channels, clipboard or file transfer features, installers, services, or
a replacement RDP client.
