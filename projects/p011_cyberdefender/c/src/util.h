#ifndef CD_UTIL_H
#define CD_UTIL_H

#include "types.h"

char *fmt_double(double x, char *out, int cap);

int parse_int(const char *tok, int *ok);

int split_line(const char *line, char parts[][MAX_ID_LEN + 8], int max_parts);

#endif
