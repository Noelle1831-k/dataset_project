#ifndef MODEL_B_COMMON_H
#define MODEL_B_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TOKEN_TEXT 40
#define MAX_TOKENS 20
#define CARD_TEXT 32
#define COND_TEXT 16
#define LINE_TEXT 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_DUP,
    ST_STATE
} StatusCode;

typedef struct {
    char id[CARD_TEXT];
    char name[CARD_TEXT];
    char condition[COND_TEXT];
    char folder[CARD_TEXT];
    char tag[CARD_TEXT];
    int64_t qty;
    int64_t value;
} Card;

typedef struct {
    char items[MAX_TOKENS][TOKEN_TEXT];
    size_t count;
} TokenList;

typedef struct {
    bool has_id;
    bool has_name;
    bool has_folder;
    bool has_tag;
    bool has_cond;
    char id[CARD_TEXT];
    char name[CARD_TEXT];
    char folder[CARD_TEXT];
    char tag[CARD_TEXT];
    char cond[COND_TEXT];
    int64_t min_qty;
    int64_t max_qty;
    int64_t min_value;
    int64_t max_value;
    int64_t limit;
    char sort[8];
    char order[8];
} SearchQuery;

typedef struct {
    Card *items;
    size_t len;
    size_t cap;
} Registry;

typedef enum {
    JRN_REGISTER = 0,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    char card_id[CARD_TEXT];
    Card card;
    bool has_card;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
    int64_t tick;
} OperationEngine;

typedef struct {
    char **items;
    size_t len;
    size_t cap;
} Lines;

typedef struct {
    int64_t cards;
    int64_t units;
    int64_t value;
    int64_t score;
} Totals;

typedef struct {
    int64_t counts[5];
} ConditionCounts;

StatusCode lex_split(const char *line, TokenList *tokens);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_query(const TokenList *tokens, size_t start, SearchQuery *query);
const char *lex_code(StatusCode status);
void lex_upper(char *text);

int64_t dom_weight(const char *condition);
int dom_condition_index(const char *condition);
StatusCode dom_build(const TokenList *tokens, size_t start, Card *card);
StatusCode dom_apply(const Card *card, const char *field, const char *raw, Card *out);
void dom_line(const Card *card, char *out, size_t cap);
int64_t dom_score(const Card *card);

StatusCode reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Card *card);
StatusCode reg_find(const Registry *registry, const char *id, const Card **out);
StatusCode reg_replace(Registry *registry, const Card *card);
StatusCode reg_remove(Registry *registry, const char *id, Card *out);
const Card *reg_items(const Registry *registry, size_t *count);
Totals reg_totals(const Registry *registry);
void reg_counts(const Registry *registry, ConditionCounts *counts);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_register(Journal *journal, const char *card_id);
StatusCode jrn_update(Journal *journal, const Card *card);
StatusCode jrn_remove(Journal *journal, const Card *card);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_replay(Journal *journal, size_t steps, JournalEntry *out);

StatusCode ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const TokenList *tokens, size_t start, Lines *lines);
StatusCode ops_update(OperationEngine *engine, const TokenList *tokens, size_t start, Lines *lines);
StatusCode ops_remove(OperationEngine *engine, const TokenList *tokens, size_t start, Lines *lines);
StatusCode ops_rollback(OperationEngine *engine, const TokenList *tokens, size_t start, Lines *lines);

StatusCode srch_run(const Registry *registry, const SearchQuery *query, Lines *lines);
StatusCode met_report(const Registry *registry, int64_t tick, Lines *lines);

bool lines_init(Lines *lines);
bool lines_add(Lines *lines, const char *text);
void lines_free(Lines *lines);

StatusCode route(OperationEngine *engine, const TokenList *tokens, Lines *lines, bool *stop);
int app_run(FILE *input, FILE *output);

#endif
