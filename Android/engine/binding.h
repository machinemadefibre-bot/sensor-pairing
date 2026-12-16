#ifndef PAIR_BINDING_H
#define PAIR_BINDING_H
enum status { OFF=-1, ACCEPT=0, OPTIONAL=1, MISSING=2, FORMAT=3, DUPLICATE=4, UNVERIFIED=5, MISMATCH=6, MULTIPLE=7 };
unsigned corner_flag(int index);
int logical_slot(int pass, int physical);
int decision(int index, int expected, int present, int valid, int actual, int clash);
int target_type(int index, int configured);
int distinct_observation(int prior, int same_pass, int same_code, int same_position);
enum { LINE_BATCH=128, MAX_SAMPLING_SIDE=4096 };
int valid_photo(unsigned width, unsigned height);
int valid_stripe(unsigned height, unsigned loaded, unsigned n);
int valid_region(int width,int height);
#endif
