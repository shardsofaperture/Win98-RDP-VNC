# Compatibility test results

Copy this file for each test environment/run. Remove secrets, usernames where
sensitive, private-key contents, and credentials before sharing it.

## Record metadata

| Field | Value |
| --- | --- |
| Test ID | |
| Date/time and time zone | |
| Tester | |
| Commit/tag | |
| Result (`pass`, `fail`, `blocked`, `not run`) | |
| Evidence location | |

## VAIO and operating system

| Field | Value |
| --- | --- |
| VAIO model and model number | |
| CPU and RAM | |
| Display adapter/mode | |
| Windows edition | |
| Windows version/build | |
| Service pack/updates | |
| Network adapter/driver | |

## Build and dependency versions

| Component | Version/source | Filename and path | Size/hash |
| --- | --- | --- | --- |
| VC6/compiler/linker | | | |
| `win98rdp.exe` | | | |
| Tera Term (`TTERMPRO.EXE`) | | | |
| TTSSH plug-in | | | |
| Microsoft RDP (`mstsc.exe`) | | | |

### Compiler output and import inspection

```text
Paste the complete VC6 Release output or give an evidence reference.
```

```text
Paste import-inspection output or give an evidence reference.
```

## Redacted configuration

```ini
[win98rdp]
ssh_host=<redacted or test hostname>
ssh_port=
ssh_username=<redacted>
key_path=
teraterm_ini=
ttermpro_path=
mstsc_path=
local_port=
remote_host=
remote_port=
tunnel_timeout_ms=
desktop_width=
desktop_height=
color_depth=
rdp_file=
```

| Endpoint/trust field | Value |
| --- | --- |
| Mac/SSH endpoint description | |
| Verified host-key algorithm/fingerprint | |
| RDP endpoint description | |
| Test directory (note spaces) | |
| Pre-existing unrelated Tera Term PID/session | |

## Scenario results

Use one row per attempt and attach exact dialogs/logs by evidence reference.

| Scenario | Expected | Actual/result | Errors/evidence |
| --- | --- | --- | --- |
| Windows 98 launcher start | Starts without missing-API error | | |
| End-to-end connection | RDP session connects through tunnel | | |
| Paths containing spaces | All configured processes/files open | | |
| Failed authentication | Error; no RDP; owned tunnel cleaned | | |
| Mac unavailable | Failure/timeout; owned tunnel cleaned | | |
| Local-port collision | Safe failure; collision not mistaken for tunnel | | |
| Normal RDP exit | Launcher exits; owned tunnel cleaned | | |
| Tunnel loss during RDP | Error; RDP and owned tunnel cleaned | | |
| Unrelated Tera Term survival | Separate process survives every scenario | | |
| Repeated runs | 20 runs without leaked owned processes | | |

## Timing

State the timing method and resolution. Add rows when a scenario is repeated.

| Scenario/run | Start | Tunnel ready | RDP visible | Exit/error | Total |
| --- | --- | --- | --- | --- | --- |
| | | | | | |

## Cleanup verification

- Owned Tera Term absent after exit: <!-- yes/no and evidence -->
- Launcher-created listener absent: <!-- yes/no and evidence -->
- RDP absent when failure requires termination: <!-- yes/no and evidence -->
- Unrelated Tera Term still running: <!-- yes/no and evidence -->
- Generated `.rdp` observed/removed: <!-- details -->

## Errors and observations

```text
Record exact error text, exit behavior, unexpected UI, and reproduction steps.
```

## Attachments and conclusion

- Screenshots (with secrets redacted):
- Logs/listener or process observations:
- Other attachments:
- Deviations from checklist:
- Follow-up issue links:
- Conclusion and release impact:
