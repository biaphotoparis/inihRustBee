/* The nine settings, in the order of the first byte of a « parse » case (port/LEAVES.md):
   0 default   1 INI_MAX_LINE=20   2 INI_ALLOW_MULTILINE=0   3 INI_ALLOW_INLINE_COMMENTS=0   4 INI_STOP_ON_FIRST_ERROR=1
   5 INI_STOP_ON_FIRST_ERROR=1 and INI_MAX_LINE=20   6 INI_HANDLER_LINENO=1   7 INI_CALL_HANDLER_ON_NEW_SECTION=1
   8 INI_ALLOW_NO_VALUE=1 */
#include <stddef.h>
#define V(n) int bee_variant_##n(const unsigned char *, size_t, unsigned char *, size_t, size_t *);
V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8)
int bee_variant(int which, const unsigned char *in, size_t n, unsigned char *out, size_t cap, size_t *len)
{
    switch (which) {
    case 0: return bee_variant_0(in, n, out, cap, len);
    case 1: return bee_variant_1(in, n, out, cap, len);
    case 2: return bee_variant_2(in, n, out, cap, len);
    case 3: return bee_variant_3(in, n, out, cap, len);
    case 4: return bee_variant_4(in, n, out, cap, len);
    case 5: return bee_variant_5(in, n, out, cap, len);
    case 6: return bee_variant_6(in, n, out, cap, len);
    case 7: return bee_variant_7(in, n, out, cap, len);
    case 8: return bee_variant_8(in, n, out, cap, len);
    default: return 1;
    }
}
