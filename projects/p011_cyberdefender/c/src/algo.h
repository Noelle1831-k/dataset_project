#ifndef CD_ALGO_H
#define CD_ALGO_H

#include "types.h"

typedef struct {
    double score;
    int idx;
} RankRow;

typedef struct {
    int n;
    double avg;
    double max_score;
    double min_score;
    int srcs;
} Stats;

double base_weight(int sev);

int src_lookup(const char keys[][MAX_ID_LEN + 1], int nkeys, const char *src);

int src_counts(const Event *evs, int n, int *out, char keys[][MAX_ID_LEN + 1]);

double risk_score(const Event *ev, const int *counts, const char keys[][MAX_ID_LEN + 1], int nkeys);

void score_table(const Event *evs, int n, double *scores, int *counts, char keys[MAX_EVENTS][MAX_ID_LEN + 1]);

const char *level_of(double score);

void sort_rows(RankRow *rows, int n, const Event *evs);

int ranked(const Event *evs, int n, int min_sev, RankRow *rows, int cap);

Stats aggregate(const Event *evs, int n);

int bump_count(Event *ev);

int apply_batch(Event *evs, int n, const char *mode, const char *src, int k);

#endif
