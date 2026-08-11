Win98 RDP Companion - eventual v0.1.0 release layout
=====================================================

This directory documents a proposed release-folder layout. It is not a release
and intentionally contains no executables or third-party binaries.

Win98RDP-v0.1.0\
  win98rdp.exe             Launcher built from this project (eventual release)
  win98rdp.ini.example     Configuration example; copy to win98rdp.ini and edit
  win98.rdp.example        Optional RDP settings example
  README.md                Overview and setup entry point
  BUILDING.md              Source-build instructions
  docs\                    Dependency, field-test, and release documentation
  LICENSE                  Project licence, when adopted
  SHA256SUMS.txt           Release-file hashes

The user must separately and legitimately acquire and install:

  * PuTTY/Plink for 32-bit Windows (plink.exe; putty.exe when needed)
  * Microsoft Remote Desktop Connection 5.2 (mstsc.exe and its support files)
  * An SSH private key and the verified SSH host-key state

Never add or redistribute plink.exe, putty.exe, mstsc.exe, their installers or
support binaries, private keys, passwords, or tokens in this folder. Their
publishers' licences remain separate from this project. See
docs\dependencies.md in the source tree for acquisition and placement guidance.
