# Building

## Visual C++ 6

Open a Visual C++ 6 command prompt and run from the repository root:

```
cl /nologo /W4 /O1 /MT /Iinclude src\main.c src\config.c src\command.c /link /subsystem:windows /out:win98rdp.exe wsock32.lib user32.lib
```

`/MT` avoids requiring a separately installed Visual C++ runtime DLL. Use an
original VC6 SDK/library set whose import libraries target Windows 98.

## Open Watcom

From an Open Watcom environment configured for Win32:

```
wcl386 -q -bt=nt -5r -ox -i=include src\main.c src\config.c src\command.c wsock32.lib user32.lib -fe=win98rdp.exe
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
