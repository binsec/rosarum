# Cyrus IMAPd 3.12.1 standalone harness

This directory contains an harness used to run the IMAPd component of Cyrus 3.12.1 standalone.

## Building

```bash
$ make harness.so
```

## Usage

```bash
$ LD_PRELOAD=/patch/to/harness.so ./imapd <arguments>
```
