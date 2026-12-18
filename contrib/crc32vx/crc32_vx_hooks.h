/* =====================================================================
 * DECODEIQ HARDENED C -- DETERMINISTIC CLEAN-C SYNTHESIS (35 RULES)
 * Standards: MISRA-C:2023, CERT-C, CWE Top 25, EU CRA Annex I
 * Status: 100% Deterministic | Zero-LLM | Undefined Behavior Eliminated
 * ===================================================================== */

#include <stdint.h>
#include <stddef.h>
#ifndef CRC32_VX_HOOKS_H
#define CRC32_VX_HOOKS_H

/**
 * CRC HOOKS
 */
ZLIB_INTERNAL extern unsigned long (*crc32_z_hook)(unsigned long crc, const unsigned char FAR *buf, z_size_t len);

#endif /* CRC32_VX_HOOKS_H */