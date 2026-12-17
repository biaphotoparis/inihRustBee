/* One setting of inih, as its own tests build it (tests/unittest.sh): this file and reference/ini.c are compiled
   together with the same -D settings, and with inih's public names changed (bee_variant.h's list, made in
   bee/reference/build-reference), so that nine copies live in one program. The answer is what tests/unittest.c
   prints for one file: the handler's log, then « e=<what ini_parse_string_length returned> ». */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../reference/ini.h"

typedef struct { unsigned char *out; size_t cap, len; int overflow; char section[50]; } sink;

static void emit(sink *s, const char *format, const char *a, const char *b, const char *c, int n)
{
    int w;
    if (s->overflow)
        return;
    w = snprintf((char *)s->out + s->len, s->cap - s->len, format, a, b, c, n);
    if (w < 0 || (size_t)w >= s->cap - s->len)
        s->overflow = 1;
    else
        s->len += (size_t)w;
}

#if INI_HANDLER_LINENO
static int dumper(void *user, const char *section, const char *name, const char *value, int lineno)
#else
static int dumper(void *user, const char *section, const char *name, const char *value)
#endif
{
    sink *s = (sink *)user;
#if !INI_HANDLER_LINENO
    int lineno = 0;
#endif
    if (!name || strcmp(section, s->section)) {
        emit(s, "... [%s]\n%s%s", section, "", "", 0);
        strncpy(s->section, section, sizeof(s->section));
        s->section[sizeof(s->section) - 1] = '\0';
    }
    if (!name)
        return 1;
#if INI_HANDLER_LINENO
    emit(s, "... %s%s%s;  line %d\n", name, value ? "=" : "", value ? value : "", lineno);
#else
    emit(s, "... %s%s%s;\n", name, value ? "=" : "", value ? value : "", 0);
#endif
    if (!value)
        return 1;
    return strcmp(name, "user") == 0 && strcmp(value, "parse_error") == 0 ? 0 : 1;
}

int VARIANT_NAME(const unsigned char *in, size_t n, unsigned char *out, size_t cap, size_t *len)
{
    sink s;
    char tail[32];
    int e;
    s.out = out; s.cap = cap; s.len = 0; s.overflow = 0; s.section[0] = '\0';
    {
        char *copy = malloc(n + 1);          /* the text ended by a zero byte, as a C string */
        if (!copy)
            return 1;
        memcpy(copy, in, n);
        copy[n] = '\0';
        e = ini_parse_string_length(copy, n, dumper, &s);
        free(copy);
    }
    snprintf(tail, sizeof tail, "e=%d\n", e);
    emit(&s, "%s%s%s", tail, "", "", 0);
    if (s.overflow)
        return 1;
    *len = s.len;
    return 0;
}
