#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDENT_CAP 33
#define KIND_CAP 8
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 40
#define HISTORY_LIMIT 64

typedef struct {
    char id[IDENT_CAP];
    char name[IDENT_CAP];
    char kind[KIND_CAP];
    long long lines;
} Module;

typedef struct {
    char from[IDENT_CAP];
    char to[IDENT_CAP];
} Edge;

typedef struct {
    Module *mods;
    size_t count;
    size_t cap;
    Edge *edges;
    size_t edge_count;
    size_t edge_cap;
} Store;

typedef struct {
    char item[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    size_t count;
} Tokens;

typedef struct {
    Store items[HISTORY_LIMIT];
    size_t count;
} History;

typedef struct {
    const char *id;
    long long lines;
    long long impact;
} RankRow;

void tokenize_line(const char *line, Tokens *out);
bool ident_ok(const char *tok);
bool parse_ll(const char *tok, long long lo, long long hi, long long *out);
bool is_kind(const char *tok);
bool is_filter(const char *tok);

void store_init(Store *st);
void store_free(Store *st);
int store_find(const Store *st, const char *id);
const Module *store_get(const Store *st, const char *id);
size_t store_count(const Store *st);
bool store_add(Store *st, const char *id, const char *name,
               const char *kind, long long lines);
void store_del(Store *st, const char *id);
int store_edge_index(const Store *st, const char *from, const char *to);
bool store_add_edge(Store *st, const char *from, const char *to);
int store_drop_incident(Store *st, const char *mid);
Store *store_clone(const Store *st);
void store_move(Store *dst, Store *src);

bool mut_is_verb(const char *verb);
bool mut_apply(Store *st, const Tokens *t);

void history_init(History *h);
void history_push_owned(History *h, Store *snap);
bool history_undo(History *h, Store *st);

bool q_edge_exists(const Store *st, const char *from, const char *to);
size_t q_out_neighbors(const Store *st, int idx, int *out, size_t cap);
size_t q_in_neighbors(const Store *st, int idx, int *out, size_t cap);
bool q_bfs(const Store *st, int a, int b, int *path, size_t *plen, size_t cap);
size_t q_impact(const Store *st, int idx, int *out, size_t cap);
void q_degrees(const Store *st, int idx, int *ind, int *outd);

void ranking_print(const Store *st, long long k);

void ana_stats(const Store *st);
void ana_impact(const Store *st, const char *mid);
void ana_list(const Store *st, const char *kind);

#endif
