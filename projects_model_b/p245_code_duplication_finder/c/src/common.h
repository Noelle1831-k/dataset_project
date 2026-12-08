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

#define MIN_BLOCK 2
#define DEFAULT_MIN_BLOCK 3
#define MAX_MIN_BLOCK 32
#define MAX_TOKENS 64
#define MAX_FILES 40
#define MAX_BLOCK_RECORDS 4096
#define MAX_HISTORY 256
#define MAX_TOKEN_POOL 2048
#define NAME_WIDTH 32
#define MAX_WORD 16
#define MAX_ARGS 16

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_NO_SCAN
} StatusCode;

typedef struct {
    char *items[MAX_ARGS];
    int count;
    bool overflow;
} WordList;

typedef struct {
    char *keys[MAX_ARGS];
    char *values[MAX_ARGS];
    int count;
} PairList;

typedef struct {
    char items[MAX_TOKENS][MAX_WORD + 1];
    int count;
} TokBuf;

typedef struct {
    char name[NAME_WIDTH + 1];
    int token_ids[MAX_TOKENS];
    int ntok;
} DomFile;

typedef struct {
    int length;
    char a_name[NAME_WIDTH + 1];
    int a_line;
    char b_name[NAME_WIDTH + 1];
    int b_line;
    char first[MAX_WORD + 1];
} DomBlock;

typedef struct {
    DomBlock *items;
    int count;
    int capacity;
    bool truncated;
} DomScan;

typedef struct {
    char kind[12];
    char name[NAME_WIDTH + 1];
    int prev[MAX_TOKENS];
    int nprev;
} JrnEntry;

typedef struct {
    char items[MAX_TOKEN_POOL][MAX_WORD + 1];
    int count;
} TokenPool;

typedef struct {
    DomFile files[MAX_FILES];
    int count;
    TokenPool pool;
} Registry;

typedef struct {
    JrnEntry entries[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
    DomScan scan;
    int scan_min;
} OpsEngine;

/* lexer.c */
bool lex_tokenize(char *line, WordList *out);
StatusCode lex_read_pairs(char **args, int nargs,
                          const char *const *allowed, int nallowed,
                          const char *const *required, int nrequired,
                          PairList *out);
const char *lex_field(const PairList *pairs, const char *key);
StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high,
                         int64_t *out);
StatusCode lex_parse_name(const char *raw, char *out);
StatusCode lex_parse_tokens(const char *raw, int max_count, TokBuf *out);
StatusCode lex_parse_optional(const PairList *pairs, const char *key,
                              int64_t fallback, int64_t low, int64_t high,
                              int64_t *out);

/* domain.c */
StatusCode dom_make_file(const char *name, const int *ids, int ntok,
                         DomFile *out);
void dom_render_block(const DomBlock *block, char *out, size_t cap);
int dom_block_cmp(const void *lhs, const void *rhs);

/* registry.c */
void reg_init(Registry *reg);
int reg_intern(Registry *reg, const char *word);
const char *reg_word(const Registry *reg, int ident);
int reg_size(const Registry *reg);
DomFile *reg_find(Registry *reg, const char *name);
bool reg_add(Registry *reg, const char *name, const int *ids, int ntok);
bool reg_drop(Registry *reg, const char *name);
bool reg_set_tokens(Registry *reg, const char *name, const int *ids, int ntok);
void reg_restore(Registry *reg, const char *name, const int *ids, int ntok);
int reg_order(const Registry *reg, const DomFile **out, int cap);
int64_t reg_total_tokens(const Registry *reg);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *kind, const char *name,
                const int *prev, int nprev);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, int count, Registry *reg);

/* search.c */
void srch_reset(DomScan *scan);
void srch_detect(const Registry *reg, int min_len, DomScan *out);
int srch_filter(const DomScan *scan, const char *name, int min_len,
                DomBlock *out, int cap);
int srch_top(const DomScan *scan, int top, DomBlock *out, int cap);

/* metrics.c */
int64_t met_percentile(const int *ordered, int count);
void met_summarize(const Registry *reg, const DomScan *scan,
                   char *out, size_t cap);

/* ops.c */
OpsEngine *ops_create(Registry *reg, Journal *journal);
void ops_destroy(OpsEngine *ops);
void ops_invalidate(OpsEngine *ops);
StatusCode ops_register(OpsEngine *ops, char **args, int nargs);
StatusCode ops_update(OpsEngine *ops, char **args, int nargs);
StatusCode ops_remove(OpsEngine *ops, char **args, int nargs);
StatusCode ops_scan(OpsEngine *ops, char **args, int nargs);
StatusCode ops_filter(OpsEngine *ops, char **args, int nargs);
StatusCode ops_report(OpsEngine *ops, char **args, int nargs);
StatusCode ops_rollback(OpsEngine *ops, char **args, int nargs);
StatusCode ops_metrics(OpsEngine *ops, char **args, int nargs);

#endif
