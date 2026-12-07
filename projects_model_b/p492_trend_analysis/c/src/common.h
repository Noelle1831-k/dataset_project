#ifndef P492_COMMON_H
#define P492_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 17
#define TOPIC_CAP 33
#define CATEGORY_CAP 16
#define TOKEN_CAP 64
#define MAX_TOKENS 14
#define MAX_PAIRS 10
#define KEY_CAP 16
#define VALUE_CAP 64
#define MAX_ITEMS 500
#define MAX_JOURNAL 2048

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP,
    ST_FULL,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char topic[TOPIC_CAP];
    char category[CATEGORY_CAP];
    int64_t sentiment;
    int64_t reach;
    int64_t engagement;
} Entity;

typedef struct {
    int count;
    Entity items[MAX_ITEMS];
} Registry;

typedef struct {
    int add_mode;
    char id[ID_CAP];
    Entity before;
} JournalEntry;

typedef struct {
    int count;
    JournalEntry entries[MAX_JOURNAL];
} Journal;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_CAP];
} Tokens;

typedef struct {
    int count;
    char keys[MAX_PAIRS][KEY_CAP];
    char values[MAX_PAIRS][VALUE_CAP];
} Pairs;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

StatusCode lex_tokenize(const char *line, Tokens *tokens);
StatusCode lex_parse_pairs(const Tokens *tokens, int start,
                           const char *const *allowed, int allowed_count,
                           Pairs *pairs);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_category(const char *text, char *out);
const char *pairs_get(const Pairs *pairs, const char *key);
bool pairs_has(const Pairs *pairs, const char *key);
const char *lex_error(StatusCode status);
void lex_upper(char *text);

bool dom_valid_word(const char *text, size_t limit, const char *extra);
int64_t dom_score(const Entity *entity);
StatusCode dom_build(const Pairs *pairs, Entity *entity);
StatusCode dom_change(const Entity *current, const Pairs *pairs, Entity *revised);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Entity *entity);
void reg_put(Registry *registry, const Entity *entity);
void reg_discard(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id, Entity *out);
Entity *reg_find(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_values(const Registry *registry, Entity *out, int capacity);

void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const char *id);
void jrn_record_before(Journal *journal, const Entity *entity);
int jrn_size(const Journal *journal);
int64_t jrn_rollback(Registry *registry, Journal *journal, int64_t steps);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_track(OperationEngine *engine, const Tokens *tokens, int start);
StatusCode ops_update(OperationEngine *engine, const Tokens *tokens, int start);
StatusCode ops_remove(OperationEngine *engine, const Tokens *tokens, int start);
StatusCode ops_rollback(OperationEngine *engine, const Tokens *tokens, int start);

typedef struct {
    bool has_id;
    bool has_category;
    bool has_min_reach;
    bool has_max_reach;
    bool has_min_score;
    bool has_max_score;
    bool has_sentiment;
    char id[ID_CAP];
    char category[CATEGORY_CAP];
    char sort[16];
    char order[8];
    int64_t min_reach;
    int64_t max_reach;
    int64_t min_score;
    int64_t max_score;
    int64_t sentiment;
    int64_t limit;
} FilterQuery;

StatusCode srch_filter(const Registry *registry, const Tokens *tokens, int start);
StatusCode srch_leaderboard(const Registry *registry, const Tokens *tokens, int start);

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
    char top[ID_CAP];
} Summary;

Summary met_summarize(const Registry *registry);
void met_report(const Registry *registry);

#endif
