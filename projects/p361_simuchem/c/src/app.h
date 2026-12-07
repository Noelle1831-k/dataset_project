#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPECIES 64
#define MAX_RUNS 512
#define MAX_ID_LEN 24
#define MAX_LINE_LEN 1024
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 80
#define HISTORY_LIMIT 1024

typedef struct {
    char sid[MAX_ID_LEN];
    int atoms;
    int bond_energy;
    int entropy;
    int barrier;
} Species;

typedef struct {
    int run_id;
    char reactant[MAX_ID_LEN];
    char catalyst[MAX_ID_LEN];
    int delta_e;
    int activation;
    int rate;
    int yield_pct;
    char verdict[MAX_ID_LEN];
} RunRecord;

typedef struct {
    Species species[MAX_SPECIES];
    int species_count;
    RunRecord runs[MAX_RUNS];
    int run_count;
    int next_run_id;
} Store;

typedef struct {
    int kind;
    char sid[MAX_ID_LEN];
    int has_previous;
    Species previous;
    int run_id;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_LIMIT];
    int count;
    int limit;
} History;

typedef struct {
    long long value;
    int run_id;
    int position;
} RankEntry;

typedef struct {
    long long value;
    RunRecord rec;
} RankPair;

typedef struct {
    int count;
    int first_id;
    int last_id;
    long long rate_sum;
    long long abs_delta_sum;
    long long activation_sum;
    long long mean_rate;
    long long mean_activation;
    long long median_rate;
    int max_rate;
    int min_rate;
    int max_activation;
    int min_activation;
    int exergic;
    int endergic;
    int neutral;
} Stats;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

void parse_line(const char *line, Tokens *toks);
bool is_space_line(const char *line);
bool parse_int_strict(const char *tok, long long *out);
bool parse_bounded(const char *tok, long long low, long long high, long long *out);
bool valid_id(const char *tok);
bool parse_verdict(const char *tok, char *out);
bool parse_key(const char *tok, char *out);

void store_init(Store *st);
void store_reset(Store *st);
Species *get_species(Store *st, const char *sid);
bool can_add_species(Store *st, const char *sid);
bool put_species(Store *st, const Species *sp);
bool remove_species(Store *st, const char *sid);
bool add_run(Store *st, const RunRecord *rec);
RunRecord *find_run(Store *st, int run_id);
bool pop_run(Store *st, RunRecord *out);

long long compute_barrier(int barrier, int factor);
int compute_delta(const Species *reactant, const Species *catalyst);
long long compute_activation(const Species *reactant, const Species *catalyst,
                             int temp_c, int pressure_kpa, int factor);
int compute_yield(long long activation);
long long compute_rate(const Species *reactant, const Species *catalyst, long long activation);
const char *classify(int delta_e);
int register_species(Store *st, const char *sid, int atoms, int bond, int entropy,
                     int barrier, Species *previous);
int simulate_run(Store *st, const char *rid, const char *cid, int temp_c,
                 int pressure_kpa, int factor, RunRecord *out);

void history_init(History *hist);
void history_clear(History *hist);
int history_depth(const History *hist);
void record_species_change(History *hist, const char *sid, const Species *previous);
void record_run_change(History *hist, const RunRecord *rec);
bool undo_last(Store *st, History *hist, char *kind);

int select_all(Store *st, RunRecord *out, int cap);
int select_by_verdict(Store *st, const char *verdict, RunRecord *out, int cap);
bool filter_query(Store *st, const char *raw, bool has_filter, RunRecord *out,
                  int cap, int *count, char *err);
void count_by_verdict(Store *st, int *exergic, int *endergic, int *neutral);

long long key_value(const RunRecord *rec, const char *key);
int sort_desc(Store *st, const char *key, RankPair *out, int cap);
int top_k(Store *st, int k, const char *key, RankEntry *out, int cap);

long long median_of(const long long *values, int n);
void collect_stats(Store *st, Stats *stats);
void format_stats(const Stats *stats, char *out, int cap);
void format_run(const RunRecord *rec, char *out, int cap);

#endif
