#include "binding.h"

int logical_slot(int pass, int physical) {
    if ((unsigned)physical>12 || (unsigned)pass>1) return -1;
    if (!pass) return physical;
    return physical>=1 && physical<=6 ? physical+12 : -1;
}

int decision(int index, int expected, int present, int valid, int actual, int clash) {
    if (expected<0) return OFF;
    if (!present) return index ? MISSING : OPTIONAL;
    if (!valid) return FORMAT;
    if (clash) return DUPLICATE;
    if (!actual) return UNVERIFIED;
    return actual==expected ? ACCEPT : MISMATCH;
}

int target_type(int index, int configured) {
    if (!index) return 5;
    if (index<1 || index>18 || configured<1 || configured>4) return OFF;
    return configured;
}

#include <limits.h>

int valid_photo(unsigned w,unsigned h) {
    return w && h && w <= INT_MAX/h && w <= UINT_MAX/(4*LINE_BATCH);
}
int valid_stripe(unsigned h,unsigned used,unsigned n) {
    return n<=LINE_BATCH && used<=h && n<=h-used;
}
int valid_region(int w,int h) {
    return w>=2 && h>=2 && w<=MAX_SAMPLING_SIDE && h<=MAX_SAMPLING_SIDE;
}

/* Repeated decoding of one label may agree. A second physical label may not. */
int distinct_observation(int prior, int same_pass, int same_code, int same_position) {
    return prior && (same_pass || !same_code || !same_position);
}

unsigned corner_flag(int i) {
    return (unsigned)i<4 ? 1u<<(unsigned)i : 0u;
}
