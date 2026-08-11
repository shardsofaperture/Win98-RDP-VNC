# Building

## Visual C++ 6

The checked-in `Win98RDP.dsw` workspace contains Debug and Release configurations
for a Win32 x86 GUI executable. Both configurations force the sources to compile
as C, define `WINVER=0x0400`, use ANSI/MBCS rather than Unicode, and link only
`kernel32.lib`, `user32.lib`, and Winsock 1.1's `wsock32.lib`. Release uses the
static multithreaded C runtime (`/MT`); Debug uses its debug counterpart (`/MTd`).
Both set the Windows subsystem version to 4.0.

### Developer Studio GUI

1. Start Visual C++ 6 and choose **File > Open Workspace**.
2. Open `Win98RDP.dsw` in the repository root.
3. Choose **Build > Set Active Configuration**.
4. Select exactly **Win98RDP - Win32 Release** or
   **Win98RDP - Win32 Debug**, then choose **OK**.
5. Choose **Build > Rebuild All**.

The Release executable is `bin\Release\win98rdp.exe`; the Debug executable is
`bin\Debug\win98rdp.exe`.

### VC6 command line

Open the **Visual C++ 6.0 Tools > Visual C++ 6.0 Command Prompt**, change to the
repository root, and run exactly one of these commands:

```bat
msdev.com Win98RDP.dsw /MAKE "Win98RDP - Win32 Release" /REBUILD
msdev.com Win98RDP.dsw /MAKE "Win98RDP - Win32 Debug" /REBUILD
```

Use an original VC6 SDK/library set whose headers and import libraries target
Windows 98. These configurations have not yet been validated with VC6 or on
Windows 98; Zach must compile them before either validation can be claimed.

## Open Watcom

From an Open Watcom environment configured for Win32:

```bat
wcl386 -q -bt=nt -5r -ox -i=include src\main.c src\config.c src\command.c ^
  wsock32.lib user32.lib -fe=win98rdp.exe
```

Select the static C runtime in the installed Watcom version and verify the
resulting imports before copying the binary. Compiler option spelling can vary
by Open Watcom release.

Copy `examples\win98rdp.ini` to `win98rdp.ini` beside the executable and edit
all deployment values. Either leave `rdp_file` empty to generate a file beside
the launcher, or point it to a supplied file such as `examples\win98.rdp`.

## Host-only tests

The portable core can be checked on a development host with `make test`. This
does not build the Win32 launcher and does not constitute Windows 98 validation.

## Runtime setup

Install a complete compatible Tera Term distribution with its matching TTSSH
plug-in; copying `TTERMPRO.EXE` alone is insufficient. Set `ttermpro_path`, and
optionally set `teraterm_ini` to an existing setup file without a conflicting
forwarding rule. Initialize host-key trust manually using that same installation,
Windows user, and setup file after verifying the fingerprint. Never use
`/nosecuritywarning`, and never store passwords or private-key passphrases in
the configuration.
