---
name: Bug report
about: Report a reproducible launcher defect
title: "[Bug] "
labels: bug
assignees: ""
---

## Summary

Describe what happened and its impact.

## Steps to reproduce

1.
2.
3.

## Expected and actual behavior

**Expected:**

**Actual:**

## Environment

- Commit or release:
- Windows edition/version/build:
- Hardware or VM:
- Compiler/build configuration (if relevant):
- Tera Term and TTSSH versions and installation hash:
- Microsoft RDP version and executable hash:
- Paths contain spaces: yes/no

## Redacted configuration

```ini
Paste the INI with credentials, private data, and sensitive hostnames removed.
```

## Errors, timing, and cleanup

- Exact error text/exit behavior:
- Time until tunnel, RDP, failure, or timeout:
- Did the launcher's Tera Term process remain?
- Did its local listener remain?
- Did an unrelated Tera Term process survive?

## Evidence

Attach redacted logs and screenshots. **Never attach passwords, private keys,
tokens, or proprietary Tera Term/Microsoft binaries.**

## Additional context

State whether the problem reproduces without the launcher and whether the SSH
and RDP endpoints were independently verified.
