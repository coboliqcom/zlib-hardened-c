# zlib-hardened-c — Deterministic CERT-C / MISRA-C / EU CRA Hardened Fork of `zlib 1.4`

[![Hardened zlib CI](https://github.com/coboliqcom/zlib-hardened-c/actions/workflows/ci.yml/badge.svg)](https://github.com/coboliqcom/zlib-hardened-c/actions/workflows/ci.yml)

**Drop-in, ABI-compatible, deterministically hardened C99 fork of Jean-loup Gailly and Mark Adler's `zlib` (`1.4.0.1-motley` mainline baseline)**, synthesized automatically by the **[DecodeIQ CodeTruth Engine](https://coboliq.com)** (`Zero-LLM`, `100% deterministic`, **79 files / 47,228 LOC audited**).

- Original upstream copyright and zlib license are preserved intact in [`LICENSE`](LICENSE) and [`README`](README).
- Full pre-hardening baseline audit and supply-chain evidence artifacts are included under [`security/`](security/):
  - **SARIF 2.1.0 Security Report:** [`security/zlib.sarif.json`](security/zlib.sarif.json) (`581` raw findings across `79` files distilled through the 3-pass funnel)
  - **CycloneDX 1.5 SBOM:** [`security/zlib.sbom.json`](security/zlib.sbom.json) (SHA-256 hashes of source artifacts)

---

## What Changed (Deterministic Hardening + Upstream `v1.4` Baseline)

| Security Standard / CWE | Upstream Pattern | Hardened Output in This Repo | Files Affected |
|---|---|---|---|
| **CERT-C MEM35 / CWE-680** | `malloc(items * size)` in fallback `zcalloc()` (upstream `zutil.c:380`) | `calloc((size_t)(items), (size_t)(size))` overflow-checked allocation (`zutil.c:388`) | `zutil.c` |
| **CERT-C MEM34 / CWE-401** | `CprPtr = (unsigned char*)realloc(CprPtr, lSizeCpr);` (upstream `contrib/testzlib/testzlib.c:226`) | Temporary-pointer realloc guard preserving original buffer on OOM (`contrib/testzlib/testzlib.c:234`) | `contrib/testzlib/testzlib.c` |
| **CERT-C FIO30 / STR31 / CWE-120** | `sprintf(buf, "unknown win32 error (%ld)", error);` (`gzlib.c`) | Bounded `snprintf(buf, sizeof(buf), ...)` | `gzlib.c` |
| **CERT-C MEM30 / CWE-416** | Raw `free(ptr);` calls in `gz*` lifecycle and `zutil.c` error paths | Explicit pointer invalidation (`free(ptr); ptr = NULL;`) | `gzlib.c`, `gzread.c`, `gzwrite.c`, `zutil.c`, `contrib/` |
| **CERT-C EXP33 / CWE-457** | Uninitialized local variables across `crc32.c`, `gzread.c`, `gzwrite.c`, `inflate.c`, `zutil.c` | Deterministic zero initialization (`= 0`, `= NULL`) | Core & `contrib/` |
| **CVE-2026-85091 Mitigation (from `v1.4` baseline)** | `gz_write()` / `gz_zero()` leaving stale `strm.next_in` on `write()` failure (`<= 1.3.2`) | Preserved upstream `v1.4` fix resetting `strm.avail_in = 0; strm.next_in = state->in;` | `gzwrite.c` |

> Note: Companion Safe Rust `#![forbid(unsafe_code)]` immunity proof modeling `CVE-2026-85091` (`v1.3.2` stale pointer overflow vs `v1.4` invariant) is published in [`cve-2026-85091-zlib-safe-rust`](https://github.com/coboliqcom/cve-2026-85091-zlib-safe-rust).

---

## Verification & Parity (MinGW GCC 15.2.0 & UBSan)

Verified locally under **GCC 15.2.0 `-O2 -Wall -Werror=implicit-function-declaration`** (**0 errors, 0 warnings**) AND with **`-fsanitize=undefined -fsanitize-trap=undefined`** (**0 UB traps**):

| Official Upstream Suite | Scope | Result |
|---|---|---|
| `test/example.c` | `adler32`, `crc32`, `uncompress()`, `gzread()`, `gzgets()`, `inflate()`, `large_inflate()`, `inflateSync()`, dictionary roundtrip (`-O2 -Wall` & `-fsanitize=undefined`) | **PASS (exit 0, 0 warnings, 0 UB traps)** |
| `test/infcover.c` | All inflate / `inflateBack` wraparound, invalid trees, and forced allocation error paths | **PASS (exit 0)** |
| `test/minigzip.c` | CLI compress/decompress pipe roundtrip (`minigzip \| minigzip -d`) | **PASS (exit 0)** |

### Build & Verify Locally

```bash
CORE="adler32.c compress.c crc32.c deflate.c gzclose.c gzlib.c gzread.c gzwrite.c infback.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c"
gcc -O2 -Wall -I. $CORE test/example.c -o example_hard && ./example_hard
gcc -O2 -Wall -I. $CORE test/infcover.c -o infcover_hard && ./infcover_hard
```

---

## Transparent Audit Notes (Upstream Baseline Remains Unchanged Here for Logic-Level Items)

In accordance with DecodeIQ's minimal ABI-preserving diff policy, the following items from the 3-pass triage remain documented for manual security review rather than rewritten automatically:
- `gzwrite.c` / `gzlib.c` / `inflate.c` / `contrib/puff` pointer/offset addition guards flagged under `CWE-190-ADD-WRAP-BOUNDS-BYPASS` (`9` Layer-2 items across `gzwrite.c:414` [upstream `403`], `inflate.c:247` [upstream `239`], `contrib/puff/puff.c`, `contrib/minizip`).
- `gzlib.c:604-605` internal error message concatenation (`strcat(state->msg, ...)`).
- `crc32.c:1266` (upstream `1258`, `C-BUGDOOR-SELF-REFERENCING-UNINITIALIZED` false-positive on `#ifdef ARMPMULL` conditional `crc = batch_soft(crc, ...)` assignment where `crc` is already initialized upstream).

---

## About

Generated deterministically by **[DecodeIQ CodeTruth Engine](https://coboliq.com)** (`C/C++ Hardening, Safe Rust Synthesis & EU CRA Annex I Compliance — 100% Air-Gapped, Zero-LLM`).

Upstream `zlib` is copyright Jean-loup Gailly and Mark Adler (`LICENSE`).
