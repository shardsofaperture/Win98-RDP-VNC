Win98 RDP Companion - eventual v0.1.0 release layout
=====================================================

This is a proposed layout, not a release, and contains no third-party binaries.

Win98RDP-v0.1.0\
  win98rdp.exe
  win98rdp.ini.example
  win98.rdp.example
  README.md
  BUILDING.md
  docs\
  LICENSE
  SHA256SUMS.txt

Users must separately acquire a complete compatible Tera Term installation with
its matching TTSSH plug-in, Microsoft Remote Desktop Connection 5.2 with its
support files, and their own private key and credentials. Never bundle only
TTERMPRO.EXE or redistribute Tera Term, TTSSH, Microsoft RDP, private keys,
passwords, or tokens. Record the exact Tera Term and TTSSH versions during VAIO
testing; no untested version is endorsed. See docs\dependencies.md.
