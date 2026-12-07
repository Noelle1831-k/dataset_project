#ifndef NINJA_COMMON_H
#define NINJA_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define NINJA_NAME_MAX 24
#define ID_CAP (ID_MAX + 1)
#define NAME_CAP (NINJA_NAME_MAX + 1)
#define LEX_LINE_CAP 65536
#define LEX_TOKEN_CAP 32
#define REG_CAP 128
#define JRN_CAP 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_UNKNOWN_CMD,
    ST_NUMBER,
    ST_RANGE,
    ST_ID,
    ST_NAME,
    ST_EXISTS,
    ST_DOWN,
    ST_NO_STAMINA,
    ST_STATUS
} StatusCode;

typedef StatusCode Status;

typedef enum { FILTER_ANY, FILTER_ACTIVE, FILTER_DOWN } FilterStatus;
typedef enum { NINJA_ACTIVE, NINJA_DOWN } NinjaState;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    int hp;
    int stamina;
    int stealth;
    int64_t score;
    int64_t missions;
    NinjaState state;
} Ninja;

typedef struct {
    Ninja items[REG_CAP];
    size_t count;
} Registry;

typedef enum { JRN_ADDED, JRN_RESTORE } JournalKind;

typedef struct {
    JournalKind kind;
    char id[ID_CAP];
    Ninja before;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_CAP];
    size_t depth;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OpsContext;

/* lexer.c */
bool lex_read_line(FILE *input, char *line, size_t capacity);
void lex_trim(char *line);
size_t lex_split(char *line, char **tokens, size_t capacity);
Status lex_require_arity(size_t actual, size_t expected);
Status lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value);
Status lex_parse_ident(const char *token, size_t maximum, char *out, size_t cap);
Status lex_parse_status(const char *token, FilterStatus *status);
bool lex_word_eq(const char *token, const char *upper_word);
const char *lex_status_name(StatusCode status);

/* domain.c */
void dom_init(Ninja *ninja, const char *id, const char *name,
              int hp, int stamina, int stealth);
void dom_clone(Ninja *target, const Ninja *source);
NinjaState dom_state_for(int hp);
const char *dom_state_name(NinjaState state);
void dom_refresh_state(Ninja *ninja);
const char *dom_tier_for(int64_t score);
int dom_tier_rank(int64_t score);

/* registry.c */
void reg_init(Registry *reg);
bool reg_add(Registry *reg, const Ninja *ninja);
Ninja *reg_find(Registry *reg, const char *id);
bool reg_remove(Registry *reg, const char *id);
void reg_put(Registry *reg, const Ninja *ninja);
size_t reg_snapshot(const Registry *reg, const Ninja **snapshot, size_t capacity);
void reg_counts(const Registry *reg, size_t *active, size_t *down);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const char *id);
void jrn_record_restore(Journal *journal, const Ninja *before);
size_t jrn_depth(const Journal *journal);
Status jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *done);

/* ops.c */
void ops_init(OpsContext *ops);
Status ops_register(OpsContext *ops, char **args, size_t argc);
Status ops_update(OpsContext *ops, char **args, size_t argc);
Status ops_remove(OpsContext *ops, char **args, size_t argc);
Status ops_move(OpsContext *ops, char **args, size_t argc);
Status ops_rollback(OpsContext *ops, char **args, size_t argc);

/* search.c */
void srch_filter(Registry *reg, int64_t minimum, FilterStatus wanted);
void srch_rank(Registry *reg, int64_t limit);

/* metrics.c */
void met_report(Registry *reg);

#endif
