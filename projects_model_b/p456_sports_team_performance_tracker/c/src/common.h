#ifndef TEAM_ENGINE_COMMON_H
#define TEAM_ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TEAMS 256
#define MAX_JOURNAL 8192
#define MAX_ARGS 8
#define MAX_OUT_LINES 260
#define OUT_LINE_CAP 512

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_RANGE, ST_EXISTS,
    ST_NOT_FOUND, ST_EMPTY, ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[24];
    char value[40];
} Arg;

typedef struct {
    StatusCode status;
    char name[20];
    Arg args[MAX_ARGS];
    int argc;
} Command;

typedef struct {
    char name[24];
    char league[20];
    int64_t matches;
    int64_t wins;
    int64_t draws;
    int64_t losses;
    int64_t goals;
    int64_t assists;
    int64_t shots;
    int64_t possession_sum;
    int64_t points;
    char last[6];
} Team;

typedef struct {
    Team teams[MAX_TEAMS];
    int count;
} Registry;

typedef enum { JRN_CREATE = 1, JRN_UPDATE, JRN_MATCH } JournalKind;

typedef struct {
    JournalKind kind;
    char name[24];
    char old_league[20];
    int64_t goals;
    int64_t assists;
    int64_t shots;
    int64_t possession;
    char result[3];
    char old_last[6];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsContext;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_CAP];
    int count;
} LineList;

const char *lex_status_name(StatusCode status);
void lex_format_error(StatusCode status, const char *detail, char *out, size_t cap);
StatusCode lex_tokenize(const char *line, Command *command);
const char *lex_arg(const Command *command, const char *key);
StatusCode lex_exact(const Command *command, const char *const names[], int name_count,
                     char *detail, size_t cap);
StatusCode lex_decode_int(const char *text, int64_t *value);
StatusCode lex_validate_team(const char *name);
StatusCode lex_validate_league(const char *league);

void dom_make_team(Team *team, const char *name, const char *league);
bool dom_valid_result(const char *result);
void dom_apply_match(Team *team, int64_t goals, int64_t assists, int64_t shots,
                     int64_t possession, const char *result, char *old_last, size_t cap);
void dom_undo_match(Team *team, int64_t goals, int64_t assists, int64_t shots,
                    int64_t possession, const char *result, const char *old_last);
bool dom_metric_value(const Team *team, const char *metric, int64_t *value);
bool dom_valid_metric(const char *metric);

void reg_init(Registry *registry);
Team *reg_find(Registry *registry, const char *name);
const Team *reg_find_const(const Registry *registry, const char *name);
Team *reg_add(Registry *registry, const char *name, const char *league);
bool reg_remove(Registry *registry, const char *name);
int reg_count(const Registry *registry);
int reg_collect(const Registry *registry, const Team **out, int cap);

void jrn_init(Journal *journal);
void jrn_record_create(Journal *journal, const char *name);
void jrn_record_update(Journal *journal, const char *name, const char *old_league);
void jrn_record_match(Journal *journal, const char *name, int64_t goals, int64_t assists,
                      int64_t shots, int64_t possession, const char *result,
                      const char *old_last);
int jrn_size(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode ops_register(OpsContext *context, const Command *command, char *output, size_t cap);
StatusCode ops_amend(OpsContext *context, const Command *command, char *output, size_t cap);
StatusCode ops_record(OpsContext *context, const Command *command, char *output, size_t cap);
StatusCode ops_rollback(OpsContext *context, const Command *command, char *output, size_t cap);

void out_init(LineList *list);
bool out_push(LineList *list, const char *text);
StatusCode srch_filter(const Registry *registry, const Command *command,
                       LineList *list, char *detail, size_t cap);
StatusCode srch_leaderboard(const Registry *registry, const Command *command,
                            LineList *list, char *detail, size_t cap);

int64_t met_average_possession(const Team *team);
int64_t met_accuracy_bp(const Team *team);
StatusCode met_report(const Registry *registry, const Command *command,
                      LineList *list, char *detail, size_t cap);

#endif
