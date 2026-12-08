#ifndef FESTIVAL_COMMON_H
#define FESTIVAL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARTISTS 128
#define MAX_SNAPSHOTS 1024
#define MAX_ENTRIES 4096
#define MAX_ARGS 8
#define MAX_LINE 512
#define MAX_TOKEN 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_COMMAND,
    ST_STATE,
    ST_DUPLICATE,
    ST_ROLLBACK,
    ST_LIMIT,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char id[24];
    char name[32];
    char genre[16];
    int64_t fee;
    int64_t draw;
    bool active;
} Artist;

typedef struct {
    char key[16];
    char value[MAX_TOKEN];
} Arg;

typedef struct {
    char command[16];
    Arg args[MAX_ARGS];
    int argc;
} ParsedLine;

typedef struct {
    bool initialized;
    int64_t budget;
    int64_t capacity;
    int64_t weather;
    int64_t competition;
    int64_t day;
    int64_t total_revenue;
    int64_t total_cost;
    int64_t last_attendance;
    int64_t last_satisfaction;
    Artist artists[MAX_ARTISTS];
    int count;
} Registry;

typedef struct {
    int64_t seq;
    char action[16];
    char detail[80];
} LogEntry;

typedef struct {
    Registry *snapshots;
    int depth;
    LogEntry *entries;
    int log_count;
} Journal;

const char *status_text(StatusCode code);

StatusCode lex_parse(const char *text, ParsedLine *out);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *keys[], int count);
StatusCode lex_reject(const ParsedLine *line, const char *keys[], int count);
StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low, int64_t high, int64_t *out);

StatusCode dom_parse_genre(const char *raw, char *out);
bool dom_parse_status(const char *raw, bool *active);
StatusCode dom_make_artist(const char *id, const char *name, const char *genre,
                           int64_t fee, int64_t draw, Artist *out);
int64_t dom_score(const Artist *artist);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);

void reg_reset(Registry *reg, int64_t budget, int64_t capacity,
               int64_t weather, int64_t competition);
int reg_find_index(const Registry *reg, const char *id);
const Artist *reg_find(const Registry *reg, const char *id);
Artist *reg_find_mut(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Artist *artist);
bool reg_remove(Registry *reg, const char *id);
int reg_active_count(const Registry *reg);
int64_t reg_sum_active(const Registry *reg, bool use_fee);
int reg_genre_count(const Registry *reg);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_reset(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
void jrn_record(Journal *journal, const char *action, const char *detail);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps);
void jrn_print_entries(const Journal *journal, int64_t limit);

StatusCode ops_init(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_book(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_run(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line);

StatusCode srch_print_lineup(const Registry *reg, const ParsedLine *line);
StatusCode srch_print_leaderboard(const Registry *reg, const ParsedLine *line);
void met_print_summary(const Registry *reg);

#endif
