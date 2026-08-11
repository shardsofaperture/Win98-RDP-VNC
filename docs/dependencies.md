# Runtime dependencies

The project orchestrates existing programs; it does not replace or redistribute
them. Obtain every dependency from its publisher or trusted original media and
retain the applicable license notices and acquisition records.

## PuTTY and Plink

### PuTTY compatibility requirements

Use a publisher-built, 32-bit x86 release of PuTTY/Plink that actually runs on
Windows 98 SE and supports the SSH server's enabled key exchange, host-key,
cipher, and private-key formats. The required launcher filename is `plink.exe`.
PuTTY's GUI (`putty.exe`) is useful for deliberately initializing the host-key
cache, but the launcher starts only Plink.

Current PuTTY releases might no longer support Windows 98, while old releases
might not meet the SSH server's security policy. No version is endorsed until
its exact build is recorded and exercised on the physical VAIO. Do not weaken a
production SSH service merely to accommodate an obsolete client; isolate the
test endpoint and document the risk decision instead.

### PuTTY acquisition and placement

1. Begin at the publisher's download page:
   <https://www.chiark.greenend.org.uk/~sgtatham/putty/latest.html>.
2. If the current x86 binary does not support Windows 98, use the publisher's
   archive at <https://www.chiark.greenend.org.uk/~sgtatham/putty/releases/>
   to obtain a historically appropriate release. Verify its published signature
   or checksum where available and record the exact version and hash.
3. Place `plink.exe` anywhere readable by the Windows user and set the absolute
   `plink_path` in `win98rdp.ini`. A typical test location is
   `C:\Program Files\PuTTY\plink.exe`.
4. Place the separately generated `.ppk` key in a user-controlled location and
   set `key_path`. Never place a private key in this repository or release.

PuTTY is third-party software under its own MIT-style licence. Its source and
binary distribution permissions do not make it part of this project's output.
Consult the `LICENCE` supplied with the selected PuTTY release. This project
must not bundle, mirror, modify, or redistribute `plink.exe` or `putty.exe`.

## Microsoft Remote Desktop Connection 5.2

### RDP compatibility requirements

The required client is Microsoft's 32-bit x86 Remote Desktop Connection 5.2
client compatible with Windows 98. The launcher expects the executable filename
`mstsc.exe` and passes it an `.rdp` file. Record the executable's full version
from its properties and confirm that it starts independently on the VAIO before
testing orchestration.

Do not substitute a modern Remote Desktop package or copy `mstsc.exe` alone from
another Windows installation: the client may require its matching installed
files, and licensing/support terms can differ. Preserve the complete legitimate
installer/media and its documentation.

### RDP acquisition and placement

Microsoft no longer guarantees availability of legacy downloads. Acquire the
client only from Microsoft-provided legacy media/downloads or other legitimately
licensed original media controlled by the test owner. Start with the Microsoft
Download Center at <https://www.microsoft.com/en-us/download> and retain the
download page, signature/hash, and licence evidence. Do not use an unofficial
binary mirror when publisher provenance cannot be established.

Install or extract the client only as its Microsoft instructions and licence
permit. Set `mstsc_path` to the installed `mstsc.exe`; a representative path is
`C:\Program Files\Remote Desktop\mstsc.exe`. The adjacent support files remain
where the Microsoft package installs them. Place a supplied `.rdp` file anywhere
readable and set `rdp_file`, or leave `rdp_file` empty so the launcher creates
`win98rdp-generated.rdp` beside itself.

Microsoft's client is proprietary software governed by its accompanying terms
and the underlying Windows licence. This repository and its release artifacts
must not contain `mstsc.exe`, its support binaries, or its installer.

## Release boundary

An eventual release may contain this project's `win98rdp.exe`, example
configuration, documentation, checksums, and licence files only. Users must
supply authorized copies of Plink/PuTTY, Microsoft RDP 5.2, and their own SSH
credentials. See [`../dist/README.txt`](../dist/README.txt) for the proposed
folder layout; it is a layout description, not a binary bundle.
