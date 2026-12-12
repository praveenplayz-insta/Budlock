# Security

Rules: 6-digit code, 30 s expiry, single use, tied to the requester, 3 tries then 10 min block,
one request at a time, 5 codes per 10 min, touch to reject.

The port must:
- pass `encrypted=true` only on an encrypted Bluetooth link, with a stable phone identity
- block ordinary pairing and audio connections that skip the code (otherwise the lock is useless)
- pass a NUL-terminated string as `code` to `bl_submit`

Limits: not audited. Anyone wearing a bud hears the code. An attacker can use up the request
limit and stop others from switching. Blocks reset on reboot. Pairing without a screen may
not stop an active man-in-the-middle.
