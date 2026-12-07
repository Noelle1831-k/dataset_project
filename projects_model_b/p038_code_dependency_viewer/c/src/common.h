#ifndef CODE_VIEWER_COMMON_H
#define CODE_VIEWER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_ID_MAX 24
#define DOM_MAX_DEPS 16
#define LEX_MAX_TOKENS 20
#define LEX_LINE_CAP 4096
#define LEX_DETAIL_CAP 192
#define LEX_OPT_CAP 6

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    StatusCode status;
    char code[32];
    char detail[LEX_DETAIL_CAP];
} CliError;

typedef struct {
    char storage[LEX_LINE_CAP];
    char *items[LEX_MAX_TOKENS];
    int count;
} TokenVec;

typedef struct {
    char key[24];
    char value[256];
} LexOption;

typedef struct {
    LexOption items[LEX_OPT_CAP];
    int count;
} LexOptions;

typedef struct {
    char ident[DOM_ID_MAX + 1];
    char kind[8];
    int complexity;
    char deps[DOM_MAX_DEPS][DOM_ID_MAX + 1];
    int dep_count;
} DomNode;

typedef struct {
    DomNode *nodes;
    int count;
    int capacity;
} Registry;

typedef struct {
    DomNode *nodes;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

void lex_fail(CliError *err, const char *code, const char *detail);
int lex_tokenize(const char *line, TokenVec *out, CliError *err);
int lex_parse_ident(const char *token, char *out, CliError *err);
int lex_parse_unsigned(const char *token, int low, int high,
                       const char *name, int *out, CliError *err);
int lex_parse_deps(const char *token, char out[][DOM_ID_MAX + 1],
                   int *out_count, CliError *err);
int lex_parse_options(const TokenVec *tokens, int start,
                      const char *allowed[], int allowed_count,
                      LexOptions *out, CliError *err);
const char *lex_option_value(const LexOptions *options, const char *key);

const char *dom_parse_kind(const char *token, CliError *err);
int dom_build_node(const char *ident, const char *kind, int complexity,
                   const char deps[][DOM_ID_MAX + 1], int dep_count,
                   DomNode *out, CliError *err);
int64_t dom_edge_total(const DomNode *nodes, int count);
void dom_node_line(const DomNode *node, int impact, char *out, size_t cap);

void reg_init(Registry *reg);
void reg_destroy(Registry *reg);
int reg_find(const Registry *reg, const char *ident);
int reg_exists(const Registry *reg, const char *ident);
const DomNode *reg_node_at(const Registry *reg, int index);
int reg_add(Registry *reg, const DomNode *node, CliError *err);
int reg_replace(Registry *reg, const DomNode *node, CliError *err);
int reg_remove(Registry *reg, const char *ident, CliError *err);
int reg_direct_count(const Registry *reg, const char *ident);
int reg_direct_list(const Registry *reg, const char *ident,
                    char out[][DOM_ID_MAX + 1], int cap, int *out_count);
int64_t reg_edges(const Registry *reg);
int reg_snapshot(const Registry *reg, Snapshot *out, CliError *err);
int reg_restore(Registry *reg, const Snapshot *snapshot, CliError *err);

void jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
int jrn_record(Journal *journal, const Registry *reg, CliError *err);
int jrn_size(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *reg, int steps, CliError *err);

int ops_register(Registry *reg, Journal *journal, const TokenVec *tokens,
                 CliError *err);
int ops_update(Registry *reg, Journal *journal, const TokenVec *tokens,
               CliError *err);
int ops_remove(Registry *reg, Journal *journal, const TokenVec *tokens,
               CliError *err);
int ops_rollback(Registry *reg, Journal *journal, const TokenVec *tokens,
                CliError *err);

int srch_impact(const Registry *reg, const TokenVec *tokens, CliError *err);
int srch_filter(const Registry *reg, const TokenVec *tokens, CliError *err);

int64_t met_mean_x100(const int *values, int count);
int64_t met_median_x100(int *values, int count);
void met_format_x100(int64_t value, char *out, size_t cap, CliError *err);
void met_summary(int total, int shown, const int *values, int count,
                 char *out, size_t cap);

#endif
