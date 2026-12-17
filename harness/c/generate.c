/* The generator of cases: « generate <unit> <count> [cases] », the seed (hexadecimal) on its input; writes
   /cases/cases (the judge's framing: « <u32 length><bytes> »…). Units: parse, rstrip, lskip, find_chars_or_comment.
   - FIXED cases, at every draw: the empty text and the files of inih's own tests (written below as they are), each
     in every setting for « parse »; a text with a zero byte and a first byte that names no setting (refused).
   - DRAWN cases: INI files made of lines of every kind inih tells apart: sections (closed, left open, too long),
     names and values with « = » or « : », with no value, a start-of-line comment (« ; » or « # »), a comment after
     a value (with a blank before it or without), a continuation line, a line over INI_MAX_LINE (20 and 200), a name
     over 50 characters, a byte order mark, Windows line ends, blanks of every kind, no final line end, the name
     « user » with the value « parse_error » (the handler's refusal); and now and then a byte of any value.
   The order is drawn too. A wrong unit that is accepted names a path these cases do not reach: add the case here. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LONGEST = 400 };   /* the manifest's case_bytes for « parse » */

static unsigned long long state[2];

static unsigned long long next(void)
{
    unsigned long long a = state[0], b = state[1];
    state[0] = b;
    a ^= a << 23;
    state[1] = a ^ b ^ (a >> 17) ^ (b >> 26);
    return state[1] + b;
}

static size_t below(size_t n) { return (size_t)(next() % n); }

typedef struct { unsigned char bytes[LONGEST + 8]; size_t length; } text;

static void put(text *t, int byte) { if (t->length < LONGEST) t->bytes[t->length++] = (unsigned char)byte; }
static void puts_in(text *t, const char *s) { while (*s) put(t, *s++); }

static void blanks(text *t, int may_be_empty)
{
    static const char all[] = " \t\v\f\r";
    size_t n = below(4);
    if (!may_be_empty && n == 0) n = 1;
    while (n--) put(t, all[below(below(3) ? 2 : 5)]);
}

static void word(text *t, size_t most)
{
    static const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-./";
    size_t n = 1 + below(most);
    while (n--) put(t, letters[below(sizeof letters - 1)]);
}

static void odd(text *t)
{
    /* any byte but zero (a zero byte is a refusal, drawn on its own) */
    put(t, 1 + (int)below(255));
}

static void value(text *t, size_t most)
{
    size_t n = below(most + 1);
    while (n--) {
        switch (below(14)) {
        case 0: put(t, ' '); break;
        case 1: put(t, ';'); break;
        case 2: put(t, '#'); break;
        case 3: put(t, '='); break;
        case 4: put(t, ':'); break;
        case 5: put(t, ']'); break;
        case 6: put(t, '['); break;
        case 7: put(t, '\t'); break;
        case 8: if (below(8) == 0) { odd(t); break; }
        /* fall through */
        default: put(t, "abcxyz 019_"[below(11)]);
        }
    }
}

static void eol(text *t, int crlf)
{
    if (crlf && below(2)) put(t, '\r');
    put(t, '\n');
}

static void line(text *t, int crlf, size_t room)
{
    size_t before = t->length;
    switch (below(24)) {
    case 0: case 1: puts_in(t, "["); word(t, 12); puts_in(t, "]"); if (below(3) == 0) { blanks(t, 1); puts_in(t, below(2) ? "; c" : "x"); } break;
    case 2: puts_in(t, "["); word(t, 12); break;                               /* section left open */
    case 3: puts_in(t, "["); word(t, 70); puts_in(t, "]"); break;              /* section name over 50 */
    case 4: case 5: case 6: case 7: word(t, 8); blanks(t, 1); put(t, "=:"[below(2)]); blanks(t, 1); value(t, 14); break;
    case 8: word(t, 8); blanks(t, 1); put(t, '='); value(t, 40); puts_in(t, below(2) ? " ; c" : ";c"); break;
    case 9: word(t, 8); put(t, '='); puts_in(t, below(2) ? " # c" : "x\t; c d"); break;
    case 10: word(t, 8); break;                                                /* no value: an error, or a name alone */
    case 11: blanks(t, 1); word(t, 8); blanks(t, 1); break;
    case 12: puts_in(t, below(2) ? "; " : "# "); value(t, 20); break;
    case 13: case 14: blanks(t, 0); value(t, 18); break;                       /* continuation, or a blank line */
    case 15: word(t, 70); put(t, '='); word(t, 5); break;                      /* name over 50 */
    case 16: puts_in(t, "user = parse_error"); break;
    case 17: word(t, 190); put(t, '='); word(t, 30); break;                    /* around INI_MAX_LINE 200 and 20 */
    case 18: { size_t n = 14 + below(10); while (n--) put(t, 'a' + (int)below(26)); break; } /* around 20 */
    case 19: puts_in(t, "name ="); blanks(t, 1); break;
    case 20: word(t, 3); puts_in(t, " = "); word(t, 3); puts_in(t, " ;"); break;
    case 21: put(t, '='); value(t, 6); break;                                  /* no name */
    case 22: puts_in(t, "\xEF\xBB\xBF"); word(t, 6); put(t, '='); word(t, 4); break;
    default: if (below(2)) { word(t, 8); put(t, '='); } blanks(t, 1); break;
    }
    if (t->length - before > room) t->length = before + room;
    eol(t, crlf);
}

static void ini_text(text *t, size_t most)
{
    size_t lines = below(below(4) ? 10 : 30);
    int crlf = below(5) == 0;
    t->length = 0;
    if (below(10) == 0) puts_in(t, "\xEF\xBB\xBF");
    while (lines-- && t->length + 4 < most)
        line(t, crlf, most - t->length - 3);
    if (t->length && below(5) == 0) t->length--;      /* no final line end */
    if (t->length > most) t->length = most;
    if (below(25) == 0 && t->length) t->bytes[below(t->length)] = (unsigned char)(below(256) ? 1 + below(255) : 0);
}

static const char *const fixed[] = {
        "",
        "\n",
        "[section1]\nname1=value1\nname2 = value2\n\n; comment\n[section2]\nname3 : value3\n",
        "[bad_section\nname=value\n",
        "; a comment\n# another\nname = value ; inline\nname2 = value2;not inline\nname3 = x # not a comment\n",
        "[s]\nname = first\n  second line\n\tthird line\n",
        "[s]\nuser = parse_error\nafter = 1\n",
        "\xEF\xBB\xBF[bom]\nkey=value\n",
        "[s1]\na=1\n[s2]\nb=2\n[s1]\nc=3\n",
        "[s]\nnovalue\nname=value\nanother name only\n",
        "[a_section_name_that_is_very_long_so_long_that_it_does_not_fit_in_fifty_characters]\nk=v\n",
        "[s]\nthis_line_is_longer_than_twenty=1\nshort=2\n",
        "[s]\r\nname=value\r\n; c\r\nx = y\r\n",
        "=value\n:value\n[]\n[ ]\n name = indented\n"
};

static void out_case(FILE *f, const unsigned char *bytes, size_t n)
{
    fputc((int)(n & 255), f); fputc((int)((n >> 8) & 255), f); fputc((int)((n >> 16) & 255), f); fputc((int)((n >> 24) & 255), f);
    fwrite(bytes, 1, n, f);
}

static void small_text(text *t, size_t most)
{
    static const char alphabet[] = " \t\n\v\f\r;#=:[]ab Z\xc3\xa9x\x85\xa0";
    size_t n = below(most + 1);
    t->length = 0;
    while (n--) put(t, alphabet[below(sizeof alphabet - 1)]);
    if (below(30) == 0 && t->length) t->bytes[below(t->length)] = 0;
}

int main(int argc, char **argv)
{
    char seed[256];
    unsigned long long h0 = 1469598103934665603ULL, h1 = 1099511628211ULL;
    unsigned long count, i;
    const size_t ntexts = sizeof fixed / sizeof *fixed;
    size_t k;
    FILE *out;
    const char *unit;
    int parse;
    if (argc < 3 || argc > 4)
        return 2;
    unit = argv[1];
    parse = !strcmp(unit, "parse");
    if (!parse && strcmp(unit, "rstrip") && strcmp(unit, "lskip") && strcmp(unit, "find_chars_or_comment"))
        return 2;
    count = strtoul(argv[2], NULL, 10);
    if (!fgets(seed, sizeof seed, stdin))
        return 2;
    for (k = 0; seed[k] && seed[k] != '\n'; k++) {
        h0 = (h0 ^ (unsigned char)seed[k]) * 1099511628211ULL;
        h1 = (h1 + (unsigned char)seed[k] + 0x9e3779b97f4a7c15ULL) * 6364136223846793005ULL;
    }
    state[0] = h0 | 1; state[1] = h1 ^ 0x2545f4914f6cdd1dULL;
    for (k = 0; k < 20; k++) next();
    out = fopen(argc > 3 ? argv[3] : "/cases/cases", "wb");
    if (!out)
        return 3;
    {
        static text t;
        unsigned long written = 0;
        const char *const *list = fixed;
        if (parse) {
            unsigned char refused[4] = {1, 'a', 0, 'b'};
            unsigned char nosetting[3] = {9, 'a', '\n'};
            unsigned char none[1] = {0};
            out_case(out, refused, sizeof refused); written++;
            out_case(out, nosetting, sizeof nosetting); written++;
            out_case(out, none, sizeof none); written++;
            for (k = 0; k < ntexts && written < count; k++) {
                int config;
                for (config = 0; config < 9 && written < count; config++) {
                    t.length = 0;
                    put(&t, config);
                    puts_in(&t, list[k]);
                    out_case(out, t.bytes, t.length);
                    written++;
                }
            }
            for (i = written; i < count; i++) {
                size_t most = below(4) == 0 ? LONGEST - 1 : 60 + below(300);
                text body;
                ini_text(&body, most);
                t.length = 0;
                put(&t, below(60) ? (int)below(9) : (int)below(256));
                for (k = 0; k < body.length; k++) put(&t, body.bytes[k]);
                out_case(out, t.bytes, t.length);
            }
        } else {
            unsigned char zero[2] = {'a', 0};
            out_case(out, zero, sizeof zero); written++;
            for (k = 0; k < ntexts && written < count; k++, written++) {
                /* the manifest's bound for these units is 64 bytes of text (and a first byte for the one with a set) */
                size_t n = strlen(list[k]) > 64 ? 64 : strlen(list[k]);
                text with;
                with.length = 0;
                if (!strcmp(unit, "find_chars_or_comment"))
                    put(&with, (int)(k % 3));
                for (i = 0; i < n; i++) put(&with, (unsigned char)list[k][i]);
                out_case(out, with.bytes, with.length);
            }
            for (i = written; i < count; i++) {
                small_text(&t, 64);
                if (!strcmp(unit, "find_chars_or_comment")) {
                    text with;
                    size_t j;
                    with.length = 0;
                    put(&with, below(40) ? (int)below(3) : (int)below(256));
                    for (j = 0; j < t.length; j++) put(&with, t.bytes[j]);
                    out_case(out, with.bytes, with.length);
                } else
                    out_case(out, t.bytes, t.length);
            }
        }
    }
    return fclose(out) == 0 ? 0 : 3;
}
