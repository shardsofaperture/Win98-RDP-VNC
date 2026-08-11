# Field-test checklist

Use this checklist on the physical VAIO identified in the test record. A checked
item records an observation; it does not by itself establish compatibility with
other Windows 98 systems. Keep secrets and private keys out of the repository.

## Test record and prerequisites

- [ ] Start a copy of [`test-results-template.md`](test-results-template.md) and
  record the VAIO model, Windows version, test date, and operator.
- [ ] Obtain the dependencies described in [`dependencies.md`](dependencies.md)
  without adding either third-party binary to this repository.
- [ ] Confirm that the macOS SSH service and RDP endpoint are working through an
  independent, trusted client before testing the launcher.
- [ ] Back up the VAIO and use a least-privilege SSH account and test key.
- [ ] Record hashes and version information for every file copied to the VAIO.

## Compile the VC6 Release configuration

- [ ] On the VC6 build system, open `Win98RDP.dsw` in Visual C++ 6.
- [ ] Select **Win98RDP - Win32 Release** (not Debug) and choose **Rebuild All**.
- [ ] Save the complete build log, including compiler/linker versions and all
  warnings. The build must complete with no errors.
- [ ] Confirm the output is `bin\Release\win98rdp.exe` and record its size and
  cryptographic hash.
- [ ] Inspect the executable imports using the VC6 tools and record the output;
  reject Unicode or post-Windows-98 imports.

## Copy the test files to Windows 98

- [ ] Create a test directory on the VAIO. Include a space in the directory name
  for at least one run, for example `C:\Program Files\Win98 RDP Companion`.
- [ ] Copy `win98rdp.exe`, a renamed copy of `examples\win98rdp.ini`, and,
  when used, the `.rdp` file into the planned locations.
- [ ] Copy separately acquired `TTERMPRO.EXE`, the Tera Term private key, and Microsoft
  RDP 5.2 files into their planned locations. Do not copy them into source
  control or a project release archive.
- [ ] Verify the copied sizes or hashes against the build/acquisition records.

## Initialize the Tera Term host key

The launcher passes `/I`; it cannot ask whether an unknown key should be
trusted. Initialize trust separately and verify the fingerprint out of band.

- [ ] Obtain the Mac SSH host-key fingerprint through a trusted channel.
- [ ] Run the separately acquired Tera Term GUI or Tera Term interactively as the same
  Windows user that will run the launcher.
- [ ] Connect to the configured host and SSH port, compare the entire displayed
  fingerprint with the trusted value, and accept it only on an exact match.
- [ ] Disconnect, then run Tera Term with `/I` and the intended saved session (if
  any) to confirm that no host-key prompt appears.
- [ ] Record the key algorithm and fingerprint, but not private-key material.

## Configure the INI file

- [ ] Place `win98rdp.ini` beside `win98rdp.exe`.
- [ ] Set `ssh_host`, `ssh_port`, `ssh_username`, and `key_path` for the
  least-privilege tunnel account.
- [ ] Set `ttermpro_path` and `mstsc_path` to the exact acquired executables.
- [ ] Set `local_port` to an unused loopback port and set `remote_host` and
  `remote_port` to the RDP endpoint as viewed from the Mac SSH host.
- [ ] Set a bounded `tunnel_timeout_ms`; begin with the example value of 30000.
- [ ] Set screen dimensions and color depth supported by the VAIO.
- [ ] Leave `rdp_file` empty to generate `win98rdp-generated.rdp` beside the
  launcher, or set it to an existing `.rdp` file that targets the tunnel.
- [ ] If `teraterm_ini` is set, confirm that the setup file belongs to the
  test user and contains no forwarding rule conflicting with the explicit command-line forward.
- [ ] Save a redacted copy of the configuration in the test record.

## Establish the tunnel and launch RDP

- [ ] Confirm before launch that no process is listening on `local_port`.
- [ ] Start a separate, unrelated Tera Term process and record its PID or visible
  session so its survival can be checked later.
- [ ] Start `win98rdp.exe` and note the start time.
- [ ] Observe that the configured loopback port begins accepting connections
  before Microsoft RDP opens; record the time to tunnel readiness.
- [ ] Confirm that Microsoft RDP 5.2 starts with the configured/generated file.
- [ ] Log in to the remote RDP endpoint and exercise normal keyboard, pointer,
  display, and session use. Do not infer clipboard or file-transfer support.
- [ ] Record the time to the RDP window and the end-to-end connection result.

## Normal disconnect and cleanup

- [ ] Disconnect or close RDP normally.
- [ ] Confirm the launcher exits without an error dialog.
- [ ] Confirm the launcher's loopback listener disappears promptly.
- [ ] Confirm the Tera Term child started by the launcher is gone.
- [ ] Confirm the separately started, unrelated Tera Term process is still running.
- [ ] Record whether `win98rdp-generated.rdp` remains. It is an expected output,
  not a running-process leak; remove it manually after evidence is captured.

## Failure scenarios

Run each case separately and restore the known-good configuration afterward.

### Tunnel failure

- [ ] Make the Mac unavailable or use rejected SSH credentials.
- [ ] Start the launcher and record the exact error and elapsed time.
- [ ] Confirm RDP is not left running, the owned Tera Term exits or is stopped, and
  the unrelated Tera Term process survives.
- [ ] Repeat by interrupting the tunnel while RDP is running; confirm the error
  is reported, RDP is closed, owned Tera Term is gone, and unrelated Tera Term survives.

### Timeout

- [ ] Configure a controlled target that neither opens `local_port` nor exits
  before `tunnel_timeout_ms` (do not use an uncontrolled public host).
- [ ] Start the launcher and measure from launch to the timeout dialog.
- [ ] Confirm the message reports a timeout near the configured bound, allowing
  for 100 ms polling and system scheduling.
- [ ] Confirm neither the owned Tera Term process nor RDP remains afterward and that
  the unrelated Tera Term process survives.

### Final cleanup verification

- [ ] Check the process list and loopback listeners after every scenario.
- [ ] Remove test credentials and private keys according to the test-owner's
  retention policy; do not attach them to results or issues.
- [ ] Attach redacted logs, screenshots, timings, and hashes to the test record.
- [ ] Mark each result pass, fail, blocked, or not run. Do not describe the
  launcher as validated until the complete physical-VAIO acceptance gate passes.

## Backend safety confirmations

- [ ] Record the exact Tera Term and TTSSH versions; do not endorse an untested
  version.
- [ ] Confirm the complete installation is present, not only `TTERMPRO.EXE`.
- [ ] Confirm trust was initialized with the same installation, Windows user,
  and setup file after verifying the fingerprint.
- [ ] Confirm `/nosecuritywarning` is never used and no password or private-key
  passphrase appears in the INI or process command line.
- [ ] Confirm an unrelated manually started Tera Term session survived every
  success and failure test.
