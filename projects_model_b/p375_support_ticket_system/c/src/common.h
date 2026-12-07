#ifndef P375_COMMON_H
#define P375_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARGS 12
#define KEY_CAP 16
#define VALUE_CAP 64
#define NAME_CAP 16
#define REG_CAP 1024
#define JOURNAL_CAP 2048

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS,
               ST_RANGE, ST_STATE, ST_SYNTAX, ST_COMMAND } StatusCode;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Pair;

typedef struct {
    Pair items[MAX_ARGS];
    size_t count;
} ArgMap;

typedef struct {
    char name[NAME_CAP];
    char error[NAME_CAP];
    bool ok;
    ArgMap args;
} Command;

typedef struct {
    char ticket_id[13];
    char agent[11];
    int priority;
    char category[12];
    char status[10];
    int updates;
} Ticket;

typedef struct {
    Ticket items[REG_CAP];
    size_t count;
    int64_t revision;
} Registry;

typedef struct {
    char action[10];
    char ticket_id[13];
    bool has_before;
    Ticket before;
} JournalEntry;

typedef struct {
    JournalEntry items[JOURNAL_CAP];
    size_t count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char agent[11];
    int64_t tickets;
    int64_t score;
    int64_t resolved;
    int64_t escalated;
} RankRow;

void lex_parse(const char *line, Command *command);
bool lex_has(const ArgMap *args, const char *key);
const char *lex_get(const ArgMap *args, const char *key);
bool lex_exact(const ArgMap *args, const char *const names[], size_t count);
bool lex_id(const char *raw);
bool lex_agent(const char *raw);
bool lex_priority(const char *raw, int *value);
bool lex_category(const char *raw);
bool lex_status(const char *raw);
bool lex_int(const char *raw, int64_t *value);

Ticket dom_make(const char *ticket_id, const char *agent, int priority, const char *category);
int64_t dom_score(const Ticket *ticket);
int dom_threshold(const Ticket *ticket);
bool dom_should_escalate(const Ticket *ticket);
bool dom_status_allowed(const char *current, const char *target);
Ticket dom_copy(const Ticket *ticket);

void reg_init(Registry *registry);
void reg_add(Registry *registry, const Ticket *ticket);
void reg_put(Registry *registry, const Ticket *ticket);
Ticket *reg_find(Registry *registry, const char *ticket_id);
const Ticket *reg_at(const Registry *registry, size_t index);
bool reg_erase(Registry *registry, const char *ticket_id);
size_t reg_size(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *action, const char *ticket_id, const Ticket *before);
size_t jrn_size(const Journal *journal);
bool jrn_can_rewind(const Journal *journal, int64_t steps);
bool jrn_pop(Journal *journal, JournalEntry *out);
const char *jrn_last_action(const Journal *journal);

void ops_register(OperationEngine *engine, const ArgMap *args);
void ops_update(OperationEngine *engine, const ArgMap *args);
void ops_remove(OperationEngine *engine, const ArgMap *args);
void ops_rollback(OperationEngine *engine, const ArgMap *args);
void ops_inspect(OperationEngine *engine, const ArgMap *args);

void srch_filter(const Registry *registry, const ArgMap *args);
void srch_leaderboard(const Registry *registry, const ArgMap *args);

void met_error(StatusCode status);
void met_ticket(const Ticket *ticket);
void met_inspect(const Ticket *ticket, int threshold);
void met_filter(const Ticket *tickets, size_t count, int64_t limit);
void met_leaderboard(const RankRow *rows, size_t count, int64_t limit);
int64_t met_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *values, size_t count);

#endif
