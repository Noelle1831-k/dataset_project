#ifndef ALGO_H
#define ALGO_H

#include "types.h"

typedef struct GroupInfo {
    long lo;
    long hi;
    long present[8];
    int npresent;
} GroupInfo;

long parse_decimal(const char *s, int n);
int parse_group(const char *tok, long *lo, long *hi);
int is_name_token(const char *tok);
char grade_for(double score);
double normalize(double x);
void fmt2(double x, char *buf);
int compare_violation(const void *a, const void *b);
Report run_rules(const char *text, const char *lang);
int count_tokens(const char *text);
void report_free(Report *rep);

#endif
