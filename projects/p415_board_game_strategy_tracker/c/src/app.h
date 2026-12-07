#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYS 10000
#define MAX_TARGET 1000000LL
#define MAX_TURNS 100000LL
#define MAX_POINTS 100000LL
#define MAX_RISK 1000LL
#define INT_CAP 1000000000000LL
#define MAX_TOKEN 32
#define TOKEN_SIZE 33
#define FIELD_MAX 130
#define MAX_FIELDS 8

typedef struct {
    char id[TOKEN_SIZE];
    char name[TOKEN_SIZE];
    long long points;
    long long risk;
    long long turn;
} Play;

typedef struct {
    bool active;
    char name[TOKEN_SIZE];
    long long target;
    long long max_turns;
    Play plays[MAX_PLAYS];
    int count;
    long long turn_seq;
} Store;

enum {
    OP_NONE = 0,
    OP_ADD = 1,
    OP_UPD = 2,
    OP_DEL = 3
};

typedef struct {
    int op;
    Play play;
} Record;

typedef struct {
    Record *records;
    int count;
    int cap;
} History;

typedef struct {
    long long count;
    long long sum;
    long long mean;
    long long median;
    long long low;
    long long high;
    long long risk;
    long long eval;
    char grade[2];
} Agg;

int split_fields(const char *line, char fields[][FIELD_MAX], int max_fields);
void upper_token(const char *src, char *dst, size_t size);
bool parse_int(const char *tok, long long *out);
bool valid_token(const char *tok);
bool in_range(long long value, long long low, long long high);
bool int_arg(const char *tok, long long low, long long high,
             long long *out);
void print_err(const char *code);

void make_play(Play *play, const char *id, const char *name,
               long long points, long long risk, long long turn);
void store_reset(Store *st);
bool store_init(Store *st, const char *name,
                long long target, long long max_turns);
int store_count(const Store *st);
int store_free_slots(const Store *st);
bool store_at_capacity(const Store *st);
int store_index_of(const Store *st, const char *pid);
bool store_has(const Store *st, const char *pid);
long long store_next_turn(Store *st);
void store_insert(Store *st, const Play *play);
void store_remove_at(Store *st, int idx);

void do_init(Store *st, char fields[][FIELD_MAX], int n);
void do_add(Store *st, History *hist, char fields[][FIELD_MAX], int n);
void do_upd(Store *st, History *hist, char fields[][FIELD_MAX], int n);
void do_del(Store *st, History *hist, char fields[][FIELD_MAX], int n);

void hist_reset(History *hist);
void hist_free(History *hist);
void hist_record(History *hist, int op, const Play *play);
int hist_depth(const History *hist);
int apply_inverse(Store *st, const Record *record);
bool undo_apply(Store *st, History *hist, long long k, long long *reverted);
void do_undo(Store *st, History *hist, char fields[][FIELD_MAX], int n);

bool query_matches(const Play *play, long long low, long long high,
                   long long max_risk);
void do_query(const Store *st, char fields[][FIELD_MAX], int n);

long long metric_of(const Play *play, const char *mode);
void do_top(const Store *st, char fields[][FIELD_MAX], int n);

long long trunc_div(long long num, long long den);
long long median_of(long long *points, int n);
const char *grade_of(long long eval, long long count);
void aggregate(const Store *st, Agg *agg);
void do_stats(const Store *st);

void dispatch(Store *st, History *hist, char fields[][FIELD_MAX], int n);

#endif
