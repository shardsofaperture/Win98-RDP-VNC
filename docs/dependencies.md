# Runtime dependencies

The project orchestrates externally supplied programs and does not redistribute
them. Retain publisher license and acquisition records.

## Tera Term 4 with TTSSH

The tested workflow uses `TTERMPRO.EXE` with its matching TTSSH plug-in. Supply
a complete publisher-built 32-bit Tera Term installation that actually runs on
the VAIO and interoperates with the SSH endpoint. Do not copy or bundle only
`TTERMPRO.EXE`: its matching TTSSH files and other installation files are
required. Begin with the [Tera Term project](https://teratermproject.github.io/)
and retain the selected package's license, provenance, version, and hash.

No release is endorsed until its exact **Tera Term and TTSSH versions** are
recorded and exercised on the physical VAIO. Modern versions may not run on
Windows 98 and historical versions may not satisfy a current SSH policy. Do not
weaken a production SSH service; isolate the endpoint and document risk instead.
Set `ttermpro_path` to the installed executable. `key_path` may name any
TTSSH-supported private-key file; never store a key, password, or passphrase in
this repository or `win98rdp.ini`.

If `teraterm_ini` is nonempty, it must identify an existing setup file. Use that
same complete installation, Windows user, and setup file to connect manually,
verify the entire host-key fingerprint through a trusted channel, and initialize
trust. Never use `/nosecuritywarning`. The selected setup file must not contain
a forwarding rule conflicting with the launcher's explicit `/ssh-L` rule.

Official Tera Term 4 command references:

* [Tera Term command line](https://teratermproject.github.io/manual/4/en/commandline/teraterm.html)
* [TTSSH command line](https://teratermproject.github.io/manual/4/en/commandline/ttssh.html)
* [SSH forwarding setup](https://teratermproject.github.io/manual/4/en/menu/setup-sshforward.html)

## Microsoft Remote Desktop Connection 5.2

Supply the complete legitimately acquired Microsoft 32-bit x86 RDP 5.2 client
and matching support files; do not copy `mstsc.exe` alone. Record its exact
version and verify it independently before launcher testing. `mstsc_path` names
the installed executable. A supplied `.rdp` file may be selected, or the
launcher generates one targeting loopback.

## Release boundary

Releases may contain this project's launcher, examples, documentation, license,
and checksums only. Tera Term, TTSSH, Microsoft RDP 5.2, private keys,
credentials, and third-party installers or support files are not included.
