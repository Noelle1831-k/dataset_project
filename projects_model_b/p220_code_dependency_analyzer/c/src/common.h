#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MOD_NAME_MAX 33
#define MAX_MODULES 2000
#define MAX_EDGES 20000
#define MAX_LOC 1000000
#define MAX_K 10000
#define MAX_STEPS 100000
#define MAX_TOKENS 16
#define TOKEN_BUF 1024
#define OUT_CAP 8
#define JOURNAL_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef char AdjName[MOD_NAME_MAX];

typedef struct {
    char name[MOD_NAME_MAX];
    int64_t loc;
    AdjName *out;
    int out_n;
    int out_cap;
    AdjName *in;
    int in_n;
    int in_cap;
} Node;

typedef struct {
    char src[MOD_NAME_MAX];
    char dst[MOD_NAME_MAX];
} Edge;

typedef struct {
    Node *nodes;
    int n_nodes;
    int cap_nodes;
    Edge *edges;
    int n_edges;
    int cap_edges;
} Registry;

typedef struct {
    char buf[TOKEN_BUF];
    char *tok[MAX_TOKENS];
    int n;
    char cmd[64];
} TokenList;

typedef struct {
    char **items;
    int n;
    int cap;
} Out;

typedef struct {
    Registry *reg;
    int64_t rejected;
    int64_t accepted;
    int64_t cycles;
} OpEngine;

typedef struct {
    char label[16];
    int n_nodes;
    AdjName *names;
    int64_t *locs;
    int n_edges;
    Edge *edges;
} Snapshot;

typedef struct {
    Snapshot *frames;
    int n;
    int cap;
    int64_t applied;
} Journal;

/* lexer.c */
StatusCode lex_split(const char *raw, TokenList *list);
StatusCode lex_canonical(TokenList *list);
StatusCode lex_decode_module(const TokenList *list, int index, const char **out);
StatusCode lex_decode_count(const TokenList *list, int index, int64_t lo, int64_t hi,
                            int64_t *out);
StatusCode lex_decode_signed(const TokenList *list, int index, int64_t lo, int64_t hi,
                             int64_t *out);
StatusCode lex_decode_optional(const TokenList *list, int index, int64_t fallback,
                               int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_expect_arity(const TokenList *list, int exact);
StatusCode lex_expect_range(const TokenList *list, int lo, int hi);
bool lex_is_alpha(char c);

/* domain.c */
bool dom_valid_loc(int64_t loc);
bool dom_edge_allowed(const char *src, const char *dst);
bool dom_valid_transition(int64_t before, int64_t after);
int64_t dom_density_bp(int64_t nodes, int64_t edges);
void dom_format_pair(char *buf, size_t cap, const char *src, const char *dst);

/* registry.c */
void reg_init(Registry *reg);
void reg_free(Registry *reg);
void reg_reset(Registry *reg);
int reg_node_count(const Registry *reg);
int reg_edge_count(const Registry *reg);
Node *reg_find(Registry *reg, const char *name);
bool reg_has(const Registry *reg, const char *name);
Node *reg_add_node(Registry *reg, const char *name, int64_t loc);
int reg_drop_node(Registry *reg, const char *name);
bool reg_add_edge(Registry *reg, const char *src, const char *dst);
bool reg_drop_edge(Registry *reg, const char *src, const char *dst);
bool reg_has_edge(const Registry *reg, const char *src, const char *dst);
void reg_sorted_names(Registry *reg, const char **out, int *n);
void reg_sorted_edges(Registry *reg, const Edge **out, int *n);
int reg_roots_count(const Registry *reg);
int reg_leaves_count(const Registry *reg);

/* ops.c */
void ops_init(OpEngine *ops, Registry *reg);
bool ops_reachable(const OpEngine *ops, const char *start, const char *goal);
void ops_register(OpEngine *ops, const char *name, int64_t loc, Out *out);
void ops_depend(OpEngine *ops, const char *src, const char *dst, Out *out);
void ops_undepend(OpEngine *ops, const char *src, const char *dst, Out *out);
void ops_remove(OpEngine *ops, const char *name, Out *out);
void ops_analyze(OpEngine *ops, Out *out);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *reg, const char *label, Snapshot *snap);
void jrn_push(Journal *journal, Snapshot *snap);
void jrn_restore(Registry *reg, const Snapshot *snap);
int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

/* search.c */
void srch_rank(const Registry *reg, Node **out, int *n);
int srch_impact(const Registry *reg, const char *name, const char **out, int cap);
void srch_leaderboard(Registry *reg, int64_t k, Out *out);
void srch_impact_report(Registry *reg, const char *name, Out *out);
int srch_scan_by_loc(const Registry *reg, int64_t lo, int64_t hi, const char **out);
int srch_filter_degree(const Registry *reg, int64_t min_degree, const char **out);

/* metrics.c */
void out_init(Out *out);
void out_push(Out *out, const char *line);
void out_free(Out *out);
int64_t met_mean_scaled(int64_t total, int64_t count);
int64_t met_median(int64_t *values, int count);
int64_t met_percentile(int64_t *values, int count, int64_t pct);
int64_t met_outliers(const int64_t *values, int count, int64_t floor_mean);
void met_report(const Registry *reg, Out *out);

#endif /* COMMON_H */
