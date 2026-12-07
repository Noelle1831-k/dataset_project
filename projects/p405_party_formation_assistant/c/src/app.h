#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ROSTER 512
#define MAX_PARTY 8
#define MAX_HISTORY 64
#define MAX_TOKENS 12
#define TOKEN_LEN 40
#define NAME_LEN 17
#define CLASS_LEN 8

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int id;
    char name[NAME_LEN];
    char cls[CLASS_LEN];
    int power;
    int synergy;
} Character;

typedef struct {
    Character roster[MAX_ROSTER];
    int count;
    int party[MAX_PARTY];
    int party_size;
} Store;

typedef struct {
    Character roster[MAX_ROSTER];
    int count;
    int party[MAX_PARTY];
    int party_size;
} Snapshot;

typedef struct {
    Snapshot *frames;
    int count;
} History;

typedef struct {
    int id;
    char name[NAME_LEN];
    char cls[CLASS_LEN];
    int power;
    int synergy;
} AddArgs;

typedef struct {
    int id;
    int power;
    int synergy;
} SetArgs;

typedef struct {
    int total;
    int base;
    int pair;
    int bonus;
} ScoreParts;

typedef struct {
    int count;
    int sum;
    int mean;
    int low;
    int high;
    int classes;
} RosterStats;

typedef struct {
    int score;
    int ids[MAX_PARTY];
    int size;
} PartyResult;

int tokenize_line(const char *line, TokenList *out);
int parse_int(const char *text, long long *value);
int valid_class(const char *cls);
int valid_name(const char *name);
int in_range(long long value, long long low, long long high);
int parse_add(const TokenList *tokens, AddArgs *out);
int parse_set(const TokenList *tokens, SetArgs *out);
int parse_maxsize(const TokenList *tokens, long long *value);
int parse_top(const TokenList *tokens, long long *value);

void store_reset(Store *store);
int store_find(const Store *store, int id);
Character *store_get(Store *store, int id);
int store_insert(Store *store, const Character *ch);
int store_remove(Store *store, int id);
int store_party_sorted(const Store *store, int *ids, int max_ids);
void store_snapshot(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

void history_init(History *history);
void history_free(History *history);
void history_reset(History *history);
void history_push(History *history, const Store *store);
int history_undo(History *history, Store *store);

ScoreParts evaluate_party(const Store *store, const int *ids, int count);
RosterStats roster_stats(const Store *store);
int top_k(const Store *store, int k, Character *out, int max_out);
PartyResult build_party(const Store *store, int maxsize);
int by_class(const Store *store, const char *cls, Character *out, int max_out);
int party_ids(const Store *store, int *out, int max_out);
int query_kind(const TokenList *tokens, char *mode, char *cls);

void cmd_add(Store *store, History *history, const TokenList *tokens);
void cmd_del(Store *store, History *history, const TokenList *tokens);
void cmd_set(Store *store, History *history, const TokenList *tokens);
void cmd_form(Store *store, History *history, const TokenList *tokens);
void cmd_eval(const Store *store);
void cmd_undo(Store *store, History *history, const TokenList *tokens);

#endif
