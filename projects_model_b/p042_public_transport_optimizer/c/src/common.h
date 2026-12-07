#ifndef P042_COMMON_H
#define P042_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#define MAX_ROUTES 384
#define MAX_HISTORY 900
#define MAX_TOKENS 32
#define MAX_LINE 4096
#define OUT_SIZE 8192
typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
    ST_TYPE, ST_RANGE, ST_EXISTS, ST_NO_HISTORY
} StatusCode;
typedef struct {
    char id[16];
    char mode[8];
    int distance;
    int minutes;
    int fare;
    int transfers;
    int comfort;
} Route;
typedef struct {
    Route items[MAX_ROUTES];
    int count;
    int added;
    int removed;
} Registry;
typedef struct {
    Registry states[MAX_HISTORY];
    int depth;
} Journal;
typedef struct {
    char *items[MAX_TOKENS];
    int count;
} TokenVec;
int lex_tokenize(char *line, TokenVec *tokens);
int lex_split_pair(char *token, char **key, char **value);
const char *lex_value(const TokenVec *tokens, const char *key);
int lex_count_key(const TokenVec *tokens, const char *key);
int lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_id(const char *text, char *out, size_t cap);
int lex_mode(const char *text, char *out, size_t cap);
void lex_upper(char *text);
int dom_register(const TokenVec *tokens, Route *route);
int dom_update(const TokenVec *tokens, Route *route);
int64_t dom_score(const Route *route);
int dom_mode_valid(const char *mode);
const char *dom_status_text(StatusCode status);
void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
int reg_add(Registry *registry, const Route *route);
Route *reg_get(Registry *registry, const char *id);
int reg_replace(Registry *registry, const Route *route);
int reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *source, Registry *target);
int reg_mode_count(const Registry *registry, const char *mode);
void jrn_init(Journal *journal, Registry *registry);
int jrn_commit(Journal *journal, Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int steps);
int jrn_can_rollback(const Journal *journal, int steps);
int jrn_depth(const Journal *journal);
int ops_register(Registry *registry, Journal *journal, const TokenVec *tokens, char *out);
int ops_update(Registry *registry, Journal *journal, const TokenVec *tokens, char *out);
int ops_remove(Registry *registry, Journal *journal, const TokenVec *tokens, char *out);
int ops_rollback(Registry *registry, Journal *journal, const TokenVec *tokens, char *out);
int srch_filter(Registry *registry, const TokenVec *tokens, char *out);
int srch_rank(Registry *registry, const TokenVec *tokens, char *out);
int met_report(Registry *registry, const Journal *journal, char *out);
#endif
