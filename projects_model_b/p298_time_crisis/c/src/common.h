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

#define MAX_AGENTS 128
#define MAX_JOURNAL 1024
#define KEY_CAP 25
#define VALUE_CAP 65
#define VERB_CAP 25
#define MAX_ARGS 12
#define OUT_LINES 132
#define OUT_LINE_CAP 512
#define NAME_CAP 25

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_NO_AMMO,
    ST_UNKNOWN,
    ST_CAPACITY
} StatusCode;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Arg;

typedef struct {
    char verb[VERB_CAP];
    Arg args[MAX_ARGS];
    int argc;
} Command;

typedef struct {
    int64_t id;
    char call[NAME_CAP];
    char role[16];
    char zone[NAME_CAP];
    char status[16];
    int64_t threat;
    int64_t ammo;
    int64_t medkits;
    int64_t score;
    int64_t kills;
    int64_t shots;
    int64_t engagements;
} Agent;

typedef struct {
    Agent agents[MAX_AGENTS];
    int count;
} Registry;

typedef struct {
    Agent agents[MAX_AGENTS];
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int depth;
    int limit;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
} Ops;

typedef struct {
    char lines[OUT_LINES][OUT_LINE_CAP];
    int count;
} LineBuffer;

StatusCode lex_parse_line(const char *line, Command *command, bool *is_blank);
bool lex_has(const Command *command, const char *key);
StatusCode lex_check_keys(const Command *command,
                          const char *const *allowed, int allowed_count,
                          const char *const *required, int required_count);
StatusCode lex_read_int(const Command *command, const char *key,
                        int64_t low, int64_t high, int64_t *out);
StatusCode lex_read_opt_int(const Command *command, const char *key,
                            int64_t low, int64_t high, int64_t *out, bool *present);
StatusCode lex_read_token(const Command *command, const char *key, bool upper, bool lower,
                          char *out, size_t capacity);
StatusCode lex_read_opt_token(const Command *command, const char *key, bool lower,
                              char *out, size_t capacity, bool *present);
StatusCode lex_read_choice(const Command *command, const char *key,
                           const char *const *choices, int choice_count,
                           char *out, size_t capacity);
StatusCode lex_read_opt_choice(const Command *command, const char *key,
                               const char *const *choices, int choice_count,
                               char *out, size_t capacity, bool *present);
const char *lex_status_text(StatusCode status);

const char *dom_status_for(int64_t threat);
void dom_build_agent(Agent *agent, int64_t id, const char *call, const char *role,
                     const char *zone, int64_t threat, int64_t ammo, int64_t medkits);
void dom_apply_threat(Agent *agent, int64_t drop);
void dom_agent_line(const Agent *agent, char *out, size_t capacity);
void dom_rank_line(int rank, const Agent *agent, char *out, size_t capacity);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
bool reg_contains(const Registry *registry, int64_t id);
Agent *reg_get(Registry *registry, int64_t id);
StatusCode reg_add(Registry *registry, const Agent *agent);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void reg_status_counts(const Registry *registry, int64_t *active,
                       int64_t *alert, int64_t *critical);

StatusCode jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_capture(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int *history);

StatusCode ops_init_agent(Ops *ops, const Command *command, char *out, size_t capacity);
StatusCode ops_engage(Ops *ops, const Command *command, char *out, size_t capacity);
StatusCode ops_resupply(Ops *ops, const Command *command, char *out, size_t capacity);

StatusCode srch_sort(Agent *agents, int count, const char *order);
StatusCode srch_filter(const Registry *registry, const Command *command, LineBuffer *buffer);

int64_t met_percentile(const int64_t *values, int count, int64_t percent);
int64_t met_median(const int64_t *values, int count);
StatusCode met_report_mission(const Registry *registry, LineBuffer *buffer);
StatusCode met_leaderboard(const Registry *registry, const Command *command, LineBuffer *buffer);
StatusCode met_report(const Registry *registry, const Command *command, LineBuffer *buffer);

void linebuf_init(LineBuffer *buffer);
StatusCode linebuf_add(LineBuffer *buffer, const char *text);
int run(void);

#endif
