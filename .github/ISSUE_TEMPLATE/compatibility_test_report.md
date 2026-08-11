---
name: Compatibility test report
about: Record a Windows 98, compiler, Plink, or RDP compatibility run
title: "[Compatibility] "
labels: compatibility
assignees: ""
---

## Scope and result

- Result: pass/fail/blocked/not run
- Commit or release:
- Checklist/test record link:
- Test date/time and time zone:

> A partial or VM pass is not physical-Windows-98 validation.

## System under test

- VAIO model/model number (or clearly identify VM/other hardware):
- CPU/RAM/display:
- Windows edition/version/build and updates:
- Network adapter/driver:

## Toolchain and dependencies

- VC6/compiler/linker version and Release build output:
- `win98rdp.exe` size/hash:
- Plink version, source, and hash:
- Microsoft RDP version, source, and hash:
- Host-key algorithm/fingerprint (public fingerprint only):

## Configuration

Paste or link the redacted INI. Note paths containing spaces, saved PuTTY
session use, port numbers, timeout, display size, color depth, and whether the
RDP file was supplied or generated.

## Results and timing

| Scenario | Result | Timing | Evidence/error |
| --- | --- | --- | --- |
| Launcher start | | | |
| End-to-end connection | | | |
| Paths containing spaces | | | |
| Failed authentication | | | |
| Mac unavailable | | | |
| Local-port collision | | | |
| Normal RDP exit | | | |
| Tunnel loss during RDP | | | |
| Unrelated Plink survival | | | |

## Cleanup and observations

Record owned processes/listeners after each run, whether the unrelated Plink
survived, repeated-run count, exact errors, and any deviations.

## Evidence safety

Attach only redacted logs/screenshots. **Do not attach credentials, private
keys, tokens, or proprietary PuTTY/Microsoft binaries.**
