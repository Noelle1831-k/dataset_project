#ifndef FINANCIAL_COMMON_H
#define FINANCIAL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_DOCS 512
#define MAX_CATEGORIES 64
#define MAX_TOKENS 16
#define MAX_LINE 4096
#define MAX_REPORT 8192
#define MAX_AMOUNT 1000000000000LL
#define MAX_RETENTION 36500LL

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { DOC_ACTIVE, DOC_DUE, DOC_EXPIRED } DocState;

typedef struct {
    char id[17];
    char category[13];
    int64_t amount;
    int64_t retention;
    int64_t security;
    int64_t version;
} Document;

typedef struct {
    Document docs[MAX_DOCS];
    int count;
} Registry;

typedef struct {
    Document *docs;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int depth;
    int capacity;
} JournalLog;

typedef struct {
    char name[13];
    int64_t count;
    int64_t amount;
} CategoryTotal;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max;
} Stats;

typedef enum { SORT_AMOUNT_DESC, SORT_AMOUNT_ASC, SORT_SECURITY_DESC, SORT_ID_ASC } SortMode;

int lex_split(char *line, char **tokens, int max_tokens);
bool lex_uint(const char *token, int64_t limit, int64_t *out);
bool lex_id(const char *token);
bool lex_category(const char *token);
bool lex_amount(const char *token, int64_t *out);
bool lex_retention(const char *token, int64_t *out);
bool lex_security(const char *token, int64_t *out);
bool lex_steps(const char *token, int64_t *out);
bool lex_day(const char *token, int64_t *out);
bool lex_topk(const char *token, int64_t *out);
bool lex_limit(const char *token, int64_t *out);

StatusCode dom_build(const char *id, const char *category, int64_t amount,
                     int64_t retention, int64_t security, Document *out);
StatusCode dom_revise(const Document *doc, int64_t amount, int64_t retention,
                      int64_t security, Document *out);
DocState dom_state(const Document *doc, int64_t day);
void dom_clone(const Document *source, Document *target);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
const Document *reg_find(const Registry *reg, const char *id);
bool reg_insert(Registry *reg, const Document *doc);
bool reg_replace(Registry *reg, const Document *doc);
bool reg_remove(Registry *reg, const char *id);
void reg_records(const Registry *reg, Document *out, int *count);
void reg_restore(Registry *reg, const Document *docs, int count);

void jrn_init(JournalLog *journal);
int jrn_depth(const JournalLog *journal);
void jrn_record(JournalLog *journal, const Registry *reg);
int jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps);
void jrn_free(JournalLog *journal);

void ops_register(Registry *reg, JournalLog *journal, char **args, int argc,
                  char *out, size_t out_size);
void ops_update(Registry *reg, JournalLog *journal, char **args, int argc,
                char *out, size_t out_size);
void ops_remove(Registry *reg, JournalLog *journal, char **args, int argc,
                char *out, size_t out_size);
void ops_rollback(Registry *reg, JournalLog *journal, char **args, int argc,
                  char *out, size_t out_size);

bool srch_mode(const char *token, SortMode *mode);
void srch_filter(const Registry *reg, const char *category, int64_t minimum,
                 int64_t maximum, int64_t security, SortMode mode, int64_t limit,
                 Document *rows, int *count);
int srch_top(const Document *docs, int count, int64_t day, int top_k,
             CategoryTotal *out, int max_categories);

void met_stats(const int64_t *values, int count, Stats *stats);
void met_document(const Document *doc, char *out, size_t out_size);
void met_row(const Document *doc, char *out, size_t out_size);
void met_report(int64_t day, const Document *docs, int count, int top_k,
                char *out, size_t out_size);

#endif
