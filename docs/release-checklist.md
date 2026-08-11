# v0.1.0 release checklist

Version 0.1.0 remains limited to process orchestration. Every item below is a
release gate. Record evidence in a copy of
[`test-results-template.md`](test-results-template.md); a host-only test or VM
result cannot substitute for the physical-VAIO checks.

## Build and provenance

- [ ] The clean **Win98RDP - Win32 Release** configuration builds successfully
  in Visual C++ 6 with its complete output saved.
- [ ] The resulting executable's version, size, hash, and imports are recorded.
- [ ] The release folder matches `dist/README.txt` and contains no Tera Term + TTSSH,
  Microsoft RDP, private-key, credential, or generated `.rdp` binary dependency.
- [ ] Documentation still says **designed for Windows 98**, not validated, unless
  the full physical-VAIO acceptance gate in `test-plan.md` has passed.

## Physical Windows 98 acceptance

- [ ] The Release executable launches on the recorded Windows 98 SE VAIO.
- [ ] A pre-verified Mac endpoint completes an end-to-end SSH-tunneled RDP
  connection through the launcher.
- [ ] The launcher, INI, Tera Term, key, RDP client, and `.rdp` paths containing
  spaces are exercised successfully.
- [ ] Normal RDP exit returns control, exits the launcher, and removes only the
  tunnel process owned by that launcher run.

## Required negative and lifecycle tests

- [ ] Rejected SSH authentication reports failure, does not launch RDP, and
  leaves no owned Tera Term process or listener behind.
- [ ] An unavailable Mac reports tunnel failure or bounded timeout, does not
  launch RDP, and cleans up the owned Tera Term process.
- [ ] A pre-existing listener on `local_port` causes a safe, recorded failure;
  it must not be treated as proof that the new Tera Term child established a usable
  tunnel. Any defect found is fixed and the scenario is rerun before release.
- [ ] Closing RDP normally causes the owned Tera Term process to stop and the
  launcher to exit successfully.
- [ ] If the tunnel exits while RDP runs, the launcher reports it, closes RDP,
  and leaves no owned process behind.
- [ ] A separately started, unrelated Tera Term process survives **every** success,
  failure, timeout, collision, and RDP-exit scenario.

## Evidence and release decision

- [ ] Results include VAIO/Windows details, VC6 output, exact dependency
  versions, redacted configuration, errors, timings, hashes, and screenshots.
- [ ] All failures have linked issues and have been rerun after resolution.
- [ ] The 20-run and remaining VM/physical matrix in `test-plan.md` is complete.
- [ ] The release tag and notes make no unsupported compatibility, security, or
  validation claim and do not promise deferred features.
- [ ] A maintainer records the final go/no-go decision and evidence location.
