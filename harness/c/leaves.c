/* inih's three small internal functions, reached by including ini.c as it is (default settings). Each case of
   « rstrip » and « lskip » is a text; of « find_chars_or_comment », one byte (0: no set of characters, 1: "]",
   2: "=:") and then a text. Answers: the text left (rstrip, lskip); the offset found, as a little-endian u32. */
#include <stdlib.h>
#include "../../reference/ini.c"

int bee_leaf(const char *name, const unsigned char *in, size_t n, unsigned char *out, size_t cap, size_t *len)
{
    char *s = calloc(n + 8, 1);
    int status = 0;
    if (!s)
        exit(3);
    if (!strcmp(name, "find_chars_or_comment")) {
        static const char *sets[] = {NULL, "]", "=:"};
        char *found;
        unsigned long at;
        if (n < 1 || in[0] > 2 || cap < 4) {
            free(s);
            return 1;
        }
        memcpy(s, in + 1, n - 1);
        found = ini_find_chars_or_comment(s, sets[in[0]]);
        at = (unsigned long)(found - s);
        out[0] = (unsigned char)at; out[1] = (unsigned char)(at >> 8); out[2] = (unsigned char)(at >> 16); out[3] = (unsigned char)(at >> 24);
        *len = 4;
    } else if (!strcmp(name, "rstrip")) {
        memcpy(s, in, n);
        ini_rstrip(s, s + n);
        *len = strlen(s);
        if (*len > cap) status = 1;
        else memcpy(out, s, *len);
    } else {
        char *rest;
        memcpy(s, in, n);
        rest = ini_lskip(s);
        *len = strlen(rest);
        if (*len > cap) status = 1;
        else memcpy(out, rest, *len);
    }
    free(s);
    return status;
}
