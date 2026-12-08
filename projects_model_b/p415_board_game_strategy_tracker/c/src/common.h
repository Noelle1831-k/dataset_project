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

#define MAX_STRATS 64
#define MAX_STACK 1024
#define MAX_TOKENS 10
#define TOKEN_LEN 64

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { ARCH_RUSH = 0, ARCH_CONTROL, ARCH_ECON, ARCH_HYBRID } Archetype;
typedef enum { ACT_CLAIM = 0, ACT_BUILD, ACT_STRIKE, ACT_ADAPT } Action;

typedef struct {
    int score;
    int risk;
    int focus;
    int moves;
} Snapshot;

typedef struct {
    char id[24];
    int archetype;
    int risk;
    int focus;
    int score;
    int moves;
} Strategy;

typedef struct {
    char words[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    int has_arch;
    int arch;
    int min_score;
    int sort_by_id;
    int limit;
} FilterSpec;

typedef struct {
    Strategy items[MAX_STRATS];
    int count;
} Registry;

typedef struct {
    char id[24];
    Snapshot stack[MAX_STACK];
    int top;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_STRATS];
    int count;
} Journal;

extern char g_error[24];
void lex_fail(const char *code);
int lex_split(const char *line, Tokens *out);
int lex_int(const char *token, int low, int high, int *out);
int lex_ident(const char *token, char *out);
int lex_arch(const char *token, int *out);
int lex_action(const char *token, int *out);
int lex_filter(const Tokens *tokens, int start, FilterSpec *spec);

Strategy *reg_find(Registry *reg, const char *id);
int reg_add(Registry *reg, const Strategy *item);
int reg_count(Registry *reg);
int reg_total_score(Registry *reg);

int jrn_reset(Journal *log, const char *id, Snapshot snap);
int jrn_record(Journal *log, const char *id, Snapshot snap);
Snapshot jrn_undo(Journal *log, const char *id, int count);
int jrn_turns(const Journal *log, const char *id);

Strategy dom_create(const char *id, int arch, int risk, int focus);
void dom_apply(Strategy *strategy, int action, int tile, int value);
Snapshot dom_snapshot(const Strategy *strategy);
void dom_restore(Strategy *strategy, Snapshot snap);
const char *dom_arch_name(int arch);
const char *dom_grade(int score);

int srch_filter(Registry *reg, const FilterSpec *spec, Strategy **out);
void met_report(Registry *reg);

int ops_init(Registry *reg, Journal *log, const Tokens *tokens);
int ops_move(Registry *reg, Journal *log, const Tokens *tokens);
int ops_undo(Registry *reg, Journal *log, const Tokens *tokens);
int ops_eval(Registry *reg, const Tokens *tokens);
int ops_filter(Registry *reg, const Tokens *tokens);
int ops_report(Registry *reg, const Tokens *tokens);
#endif
