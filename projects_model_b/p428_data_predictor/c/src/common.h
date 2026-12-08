#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_DATASETS 32
#define MAX_ROWS 300
#define MAX_FEATURES 8
#define MAX_ID 16
#define MAX_TARGET 12
#define MAX_TOKENS 24
#define MAX_TOKEN_LEN 128
#define MAX_JOURNAL 64
#define MAX_ACTIONS 8

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_EXISTS,
  ST_LIMIT,
  ST_SYNTAX,
  ST_STATE
} StatusCode;

typedef struct {
  int64_t feats[MAX_FEATURES];
  int nfeat;
  int64_t label;
  int index;
} DomRow;

typedef struct {
  char ident[MAX_ID + 1];
  char target[MAX_TARGET + 1];
  int k;
  DomRow rows[MAX_ROWS];
  int nrows;
  int trained;
  int64_t mae_bp;
  int exact;
  int has_eval;
} DomDataset;

typedef struct {
  char ident[MAX_ID + 1];
  char action[MAX_ACTIONS];
  DomDataset snapshot;
  int rows;
} JrnEntry;

typedef struct {
  JrnEntry entries[MAX_JOURNAL];
  int len;
} JrnLog;

typedef struct {
  DomDataset items[MAX_DATASETS];
  int len;
  int64_t total_adds;
} Registry;

typedef struct {
  char key[16];
  char value[MAX_TOKEN_LEN];
} LexPair;

typedef struct {
  int64_t dist;
  int64_t label;
  int index;
} Neighbor;

typedef struct {
  Registry *registry;
  JrnLog *journal;
} OpsEngine;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN]);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_ident(const char *text, int limit);
bool lex_parse_row(const char *text, int64_t *vals, int *nfeat);
bool lex_split_pairs(char tokens[][MAX_TOKEN_LEN], int ntokens, LexPair *pairs, int *npairs);
bool lex_has_exact_keys(const LexPair *pairs, int npairs, const char *const *keys, int key_count);
const char *lex_value(const LexPair *pairs, int npairs, const char *key);
void lex_upper(char *text);

void dom_init(DomDataset *dataset, const char *ident, const char *target, int k);
int dom_width(const DomDataset *dataset);
void dom_invalidate(DomDataset *dataset);
int64_t dom_round_half_away(int64_t numerator, int64_t denominator);
StatusCode dom_check_new(bool args_ok, bool exists, int count);
StatusCode dom_check_row(const DomDataset *dataset, bool row_ok, bool label_ok, int width);
void dom_adopt(DomDataset *dataset, const DomDataset *snapshot);
const char *dom_status_text(StatusCode status);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *ident);
DomDataset *reg_find(Registry *registry, const char *ident);
StatusCode reg_put(Registry *registry, const DomDataset *dataset);
int reg_count(const Registry *registry);
int reg_evaluated(Registry *registry, DomDataset **out, int cap);
int64_t reg_total_rows(const Registry *registry);

void jrn_init(JrnLog *log);
void jrn_push(JrnLog *log, const char *ident, const char *action, const DomDataset *dataset);
bool jrn_pop(JrnLog *log, const char *ident, JrnEntry *out);
int jrn_depth(const JrnLog *log, const char *ident);

int64_t srch_manhattan(const int64_t *feats, int nfeat, const DomRow *row);
int srch_rank(const int64_t *feats, int nfeat, const DomDataset *dataset,
              int limit, int exclude_index, Neighbor *out, int cap);
int srch_compare_dataset_ptrs(const void *left, const void *right);

int64_t met_predict_value(const Neighbor *neighbors, int count);
int64_t met_mae_bp(int64_t total_error, int samples);
int64_t met_total_distance(const Neighbor *neighbors, int count);
void met_format_rank(char *buffer, size_t cap, int position, const DomDataset *dataset);
void met_format_summary(char *buffer, size_t cap, int datasets, int evaluated);

void ops_init(OpsEngine *engine, Registry *registry, JrnLog *journal);
void ops_create(OpsEngine *engine, const char *ident, const char *target, int k);
void ops_add(OpsEngine *engine, const char *ident, bool row_ok, const int64_t *feats,
             int nfeat, bool label_ok, int64_t label);
void ops_train(OpsEngine *engine, const char *ident);
void ops_predict(OpsEngine *engine, const char *ident, bool row_ok, const int64_t *feats, int nfeat);
void ops_evaluate(OpsEngine *engine, const char *ident);
void ops_undo(OpsEngine *engine, const char *ident);
void ops_report(OpsEngine *engine);

#endif
