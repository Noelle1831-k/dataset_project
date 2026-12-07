#ifndef SALES_COMMON_H
#define SALES_COMMON_H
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
#define REP_CAP 13
#define REGION_CAP 9
#define WORDS_MAX 16
#define WORD_CAP 32
#define OPTIONS_MAX 8
#define RECORDS_MAX 512
#define GOALS_MAX 128
#define JOURNAL_MAX 2048
#define OUTPUT_CAP 65536
#define AMOUNT_MAX 1000000000LL

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { int valid; int count; char words[WORDS_MAX][WORD_CAP]; } Tokenized;
void lex_tokenize(const char *line, Tokenized *out);
StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_ident(const char *text, size_t limit, char *out);
StatusCode lex_status(const char *text, char *out);

typedef struct { char key[16]; char value[WORD_CAP]; } LexOption;
typedef struct { int count; LexOption items[OPTIONS_MAX]; } LexOptions;
StatusCode lex_options(const Tokenized *tokens, const char *allowed[], size_t allowed_count,
                       LexOptions *out);
const char *lex_option(const LexOptions *options, const char *key);

typedef struct {
    char id[ID_CAP];
    char rep[REP_CAP];
    char region[REGION_CAP];
    int64_t amount;
    int closed;
} Sale;

StatusCode dom_build(const char *id, const char *rep, const char *region,
                     int64_t amount, Sale *out);
void dom_close(Sale *sale);
int dom_goal_ok(int64_t target);
int64_t dom_median(int64_t *values, size_t count);
const char *dom_status(const Sale *sale);

typedef struct { char rep[REP_CAP]; int64_t target; } Goal;
typedef struct {
    Sale records[RECORDS_MAX];
    size_t count;
    Goal goals[GOALS_MAX];
    size_t goal_count;
} Registry;

void reg_init(Registry *reg);
size_t reg_count(const Registry *reg);
size_t reg_find_index(const Registry *reg, const char *id);
Sale *reg_find(Registry *reg, const char *id);
const Sale *reg_find_const(const Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Sale *sale);
StatusCode reg_remove(Registry *reg, const char *id, Sale *removed);
int reg_goal(const Registry *reg, const char *rep, int64_t *target);
StatusCode reg_set_goal(Registry *reg, const char *rep, int64_t target);
StatusCode reg_remove_goal(Registry *reg, const char *rep);
void reg_sales_for(const Registry *reg, const char *rep, Sale *out, size_t cap, size_t *count);

typedef enum { J_ADD = 0, J_UPDATE, J_CLOSE, J_REMOVE, J_GOAL } JournalKind;
typedef struct {
    JournalKind kind;
    char id[ID_CAP];
    char rep[REP_CAP];
    Sale removed;
    int64_t old_amount;
    int had_goal;
    int64_t old_goal;
} JournalEntry;

typedef struct { JournalEntry entries[JOURNAL_MAX]; size_t count; } Journal;

void jrn_init(Journal *journal);
void jrn_add(Journal *journal, const Sale *sale);
void jrn_update(Journal *journal, const Sale *sale);
void jrn_close(Journal *journal, const Sale *sale);
void jrn_remove(Journal *journal, const Sale *sale);
void jrn_goal(Journal *journal, const char *rep, int had_goal, int64_t old_goal);
StatusCode jrn_rollback(Registry *reg, Journal *journal, size_t steps, size_t *remaining);

StatusCode ops_register(Registry *reg, Journal *journal, const char *id, const char *rep,
                        const char *region, int64_t amount, char *out, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const char *id, int64_t amount,
                      char *out, size_t cap);
StatusCode ops_close(Registry *reg, Journal *journal, const char *id, char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *id, char *out, size_t cap);
StatusCode ops_goal(Registry *reg, Journal *journal, const char *rep, int64_t target,
                    char *out, size_t cap);

typedef struct { char rep[REP_CAP]; int64_t revenue; size_t deals; } BoardRow;

size_t srch_filter(const Registry *reg, const char *region, const char *status,
                   int64_t low, int64_t high, Sale *out, size_t cap);
size_t srch_leaderboard(const Registry *reg, size_t limit, BoardRow *out, size_t cap);

int met_render_sales(const Sale *rows, size_t count, char *out, size_t cap);
int met_report(const Registry *reg, const char *rep, char *out, size_t cap);
int met_board(const Registry *reg, size_t rank, const BoardRow *row, char *out, size_t cap);
#endif
