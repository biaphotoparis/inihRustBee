/* The reference's driver: « reference <unit> [cases [answers]] » reads a file of cases (/cases/cases) and writes a
   file of answers (/answers/answers), one answer per case. Framing (the judge's, little-endian): cases
   « <u32 length><bytes> »…, answers « <u32 index><u8 status><u32 length><bytes> »…; status 0 with the answer, or
   1, a refusal, with nothing.

   It holds inih's own ini.c, unchanged (reference/ini.c). The units are the same function in nine settings of
   inih (the ones its own tests build with: variant_*.c, each compiled with its settings and its symbols
   prefixed), and three of its small internal functions, reached by including ini.c as it is (leaves.c).
   Each unit is made a total function: a case that holds a zero byte is refused, since inih reads C strings. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Defined in variants.c (nine copies of inih, each with its settings) and leaves.c (inih's internal functions). */
int bee_variant(int which, const unsigned char *in, size_t n, unsigned char *out, size_t cap, size_t *len);
int bee_leaf(const char *name, const unsigned char *in, size_t n, unsigned char *out, size_t cap, size_t *len);

static unsigned long u32_at(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) | ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static void put_u32(FILE *f, unsigned long v)
{
    fputc((int)(v & 255), f); fputc((int)((v >> 8) & 255), f); fputc((int)((v >> 16) & 255), f); fputc((int)((v >> 24) & 255), f);
}

int main(int argc, char **argv)
{
    static const char *leaves[] = {"rstrip", "lskip", "find_chars_or_comment"};
    const char *unit;
    int is_leaf = 0, is_parse = 0;
    FILE *in, *out;
    unsigned char *cases;
    long size;
    size_t at = 0, i;
    unsigned long index = 0;
    if (argc < 2 || argc > 4)
        return 2;
    unit = argv[1];
    is_parse = !strcmp(unit, "parse");
    for (i = 0; i < sizeof leaves / sizeof *leaves; i++)
        if (!strcmp(unit, leaves[i]))
            is_leaf = 1;
    if (!is_parse && !is_leaf)
        return 2;
    in = fopen(argc > 2 ? argv[2] : "/cases/cases", "rb");
    if (!in || fseek(in, 0, SEEK_END) || (size = ftell(in)) < 0 || fseek(in, 0, SEEK_SET))
        return 3;
    cases = malloc((size_t)size + 1);
    if (!cases || fread(cases, 1, (size_t)size, in) != (size_t)size)
        return 3;
    fclose(in);
    out = fopen(argc > 3 ? argv[3] : "/answers/answers", "wb");
    if (!out)
        return 3;
    while (at + 4 <= (size_t)size) {
        unsigned long n = u32_at(cases + at);
        size_t cap = 80 * n + 4096, len = 0;
        unsigned char *copy, *buffer;
        int status;
        at += 4;
        if (n > (size_t)size - at)
            return 3;
        /* the case in a block of its own, of exactly its length, so that a read beyond it is seen by the sanitizer */
        copy = malloc(n ? n : 1);
        buffer = calloc(cap, 1);
        if (!copy || !buffer)
            return 3;
        memcpy(copy, cases + at, n);
        if (memchr(copy, 0, n) && !is_parse)
            status = 1;                         /* the leaves take a text ended by a zero byte */
        else if (is_parse) {
            /* the first byte of a case of « parse » says which setting; the rest is the INI text */
            if (n < 1 || copy[0] >= 9 || memchr(copy + 1, 0, n - 1))
                status = 1;
            else
                status = bee_variant(copy[0], copy + 1, n - 1, buffer, cap, &len);
        } else
            status = bee_leaf(unit, copy, n, buffer, cap, &len);
        if (status == 0 && len > cap)
            return 4;
        put_u32(out, index++);
        fputc(status, out);
        put_u32(out, status == 0 ? len : 0);
        if (status == 0)
            fwrite(buffer, 1, len, out);
        free(copy);
        free(buffer);
        at += n;
    }
    free(cases);
    return (at == (size_t)size && fclose(out) == 0) ? 0 : 3;
}
