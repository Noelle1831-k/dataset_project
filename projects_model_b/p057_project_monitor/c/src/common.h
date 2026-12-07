#ifndef PROJECT_MONITOR_COMMON_H
#define PROJECT_MONITOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 24
#define ID_BUF 25
#define TOKEN_MAX 128
#define TOKENS_MAX 10
#define REG_MAX 256
#define JOURNAL_MAX 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char ident[ID_BUF];
    int64_t budget;
    int64_t deadline;
    int64_t progress;
    int64_t spent;
} Project;

typedef struct {
    Project items[REG_MAX];
    int count;
} Registry;

typedef struct {
    int kind;
    char ident[ID_BUF];
    Project project;
    bool has_project;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_MAX];
    int count;
} Journal;

typedef struct {
    char items[TOKENS_MAX][TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    bool has_status;
    char status[16];
    int64_t min_progress;
    int64_t max_spend;
    char sort[16];
    bool desc;
    int top;
} FilterSpec;

typedef struct {
    int64_t count;
    int64_t budget;
    int64_t spent;
    int64_t utilization;
    int64_t avg_progress;
    int64_t median_progress;
    int64_t p90_progress;
    int64_t risk_mean;
    int64_t outliers;
    int64_t done;
    int64_t critical;
} Summary;

extern const int64_t BUDGET_MAX;
extern const int64_t DEADLINE_MAX;
extern const int64_t PROGRESS_MAX;
extern const int64_t RISK_CRITICAL;
extern const int64_t RISK_WATCH;

bool lex_split(const char *line, TokenList *tokens, const char **err);
bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out,
             const char **err);
bool lex_id(const char *text, char out[ID_BUF], const char **err);
bool lex_pair(const char *text, char key[32], char value[TOKEN_MAX],
              const char **err);
bool lex_enum(const char *text, const char *const *choices, int count,
              char out[32], const char **err);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_deadline_pressure(const Project *project);
int64_t dom_overspend_bp(const Project *project);
int64_t dom_risk(const Project *project);
const char *dom_status(const Project *project);
Project dom_build(const char *ident, int64_t budget, int64_t deadline);
Project dom_apply_update(const Project *project, int64_t progress_delta,
                         int64_t spend_delta);

int reg_find(const Registry *registry, const char *ident);
Project *reg_get(Registry *registry, const char *ident);
bool reg_add(Registry *registry, const Project *project, const char **err);
bool reg_restore(Registry *registry, const Project *project, const char **err);
bool reg_remove(Registry *registry, const char *ident, Project *out,
                const char **err);

void jrn_init(Journal *journal);
bool jrn_record_register(Journal *journal, const char *ident, const char **err);
bool jrn_record_snapshot(Journal *journal, int kind, const Project *project,
                         const char **err);
bool jrn_pop(Journal *journal, JournalEntry *out);
int jrn_remaining(const Journal *journal);

bool ops_register(Registry *registry, Journal *journal, const TokenList *args,
                  const char **err);
bool ops_update(Registry *registry, Journal *journal, const TokenList *args,
                const char **err);
bool ops_remove(Registry *registry, Journal *journal, const TokenList *args,
                const char **err);
bool ops_rollback(Registry *registry, Journal *journal, const TokenList *args,
                  const char **err);

bool srch_parse_filter(const TokenList *args, FilterSpec *spec, const char **err);
int64_t srch_metric_value(const Project *project, const char *metric);
int srch_filter(const Registry *registry, const FilterSpec *spec,
                Project *out, int capacity);
int srch_leaderboard(const Registry *registry, const char *metric, int top,
                     Project *out, int capacity);

void met_summary(const Project *projects, int count, Summary *summary);
void met_print_report(const Registry *registry);
void met_print_project(const Project *project);

#endif
