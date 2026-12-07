#ifndef SCHEDULER_COMMON_H
#define SCHEDULER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_LINE 240
#define MAX_ID 16
#define MAX_OWNER 12
#define MAX_TOKENS 16
#define MAX_KEY 23
#define MAX_RAW 239

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[MAX_KEY + 1];
    char raw[MAX_RAW + 1];
} Token;

typedef struct {
    char command[16];
    Token tokens[MAX_TOKENS];
    int ntokens;
    const char *error;
} Lexed;

typedef struct {
    char id[MAX_ID + 1];
    char owner[MAX_OWNER + 1];
    int priority;
    int effort;
    int due;
    int progress;
} Task;

typedef struct {
    Task *items;
    int len;
    int cap;
} Registry;

typedef struct {
    char id[MAX_ID + 1];
    char owner[MAX_OWNER + 1];
    int priority;
    int effort;
    int due;
    int progress;
} TaskSnapshot;

typedef struct {
    TaskSnapshot *items;
    int len;
    int cap;
} State;

typedef struct {
    int sequence;
    char action[16];
    State state;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int len;
    int cap;
} Journal;

typedef struct {
    char **items;
    int len;
    int cap;
} Lines;

typedef struct {
    StatusCode status;
    char line[192];
} OpResult;

typedef struct {
    bool has_priority;
    bool has_effort;
    bool has_due;
    bool has_progress;
    int priority;
    int effort;
    int due;
    int progress;
} Changes;

void lex_trim(char *text);
Lexed lex_decode(const char *line);
const char *lex_find(const Lexed *lexed, const char *key);
StatusCode lex_require(const Lexed *lexed, const char *const *required, int required_count,
                       const char *const *allowed, int allowed_count);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_valid_word(const char *raw, int limit);
bool lex_parse_status(const char *raw);
const char *err_code(StatusCode status);

const char *dom_status(int progress);
void dom_make(Task *task, const char *id, const char *owner, int priority, int effort, int due);
bool dom_update(Task *task, const Changes *changes);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Task *task);
Task *reg_get(Registry *registry, const char *id);
const Task *reg_get_const(const Registry *registry, const char *id);
int reg_count_status(const Registry *registry, const char *status);
bool reg_snapshot(const Registry *registry, State *state);
void reg_restore(Registry *registry, const State *state);
void state_free(State *state);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *action, const Registry *registry);
int jrn_depth(const Journal *journal);
StatusCode jrn_undo(Journal *journal, int steps, Registry *registry, int *revision);

StatusCode ops_register(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result);
StatusCode ops_update(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result);
StatusCode ops_assign(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result);
StatusCode ops_progress(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result);

StatusCode srch_filter(const Registry *registry, const Lexed *lexed, Lines *lines);
const char *met_task_line(const Task *task, char buffer[256]);
StatusCode met_leaderboard(const Registry *registry, int top, Lines *lines);

bool lines_push(Lines *lines, const char *text);
void lines_init(Lines *lines);
void lines_free(Lines *lines);

#endif
