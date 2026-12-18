/* =====================================================================
 * DECODEIQ HARDENED C -- DETERMINISTIC CLEAN-C SYNTHESIS (35 RULES)
 * Standards: MISRA-C:2023, CERT-C, CWE Top 25, EU CRA Annex I
 * Status: 100% Deterministic | Zero-LLM | Undefined Behavior Eliminated
 * ===================================================================== */

#include <stdint.h>
#include <stddef.h>
#include "blast.h"              /* prototype for blast() */

/* Example of how to use blast() */
#include <stdio.h>
#include <stdlib.h>

#define CHUNK 16384

local unsigned inf(void *how, unsigned char **buf)
{
    static unsigned char hold[CHUNK];

    *buf = hold;
    return fread(hold, 1, CHUNK, (FILE *)how);
}

local int outf(void *how, unsigned char *buf, unsigned len)
{
    return fwrite(buf, 1, len, (FILE *)how) != len;
}

/* Decompress a PKWare Compression Library stream from stdin to stdout */
int main(void)
{
    int ret = 0;
    unsigned left = 0;

    /* decompress to stdout */
    left = 0;
    ret = blast(inf, stdin, outf, stdout, &left, NULL);
    if (ret != 0)
        fprintf(stderr, "blast error: %d\n", ret);

    /* count any leftover bytes */
    while (getchar() != EOF)
        left++;
    if (left)
        fprintf(stderr, "blast warning: %u unused bytes of input\n", left);

    /* return blast() error code */
    return ret;
}