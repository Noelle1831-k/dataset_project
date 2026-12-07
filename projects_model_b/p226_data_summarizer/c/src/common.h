#ifndef DATA_SUMMARIZER_COMMON_H
#define DATA_SUMMARIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARGS 8
#define MAX_ARG_LEN 32
#define MAX_RECORDS 300
#define MAX_HISTORY 600
#define MAX_TOKEN_LEN 12
#define MAX_ORDER 300

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_UNKNOWN, ST_BAD_ID, ST_BAD_GROUP,
    ST_BAD_VALUE, ST_BAD_TAG, ST_BAD_ARG, ST_DUPLICATE, ST_NOT_FOUND,
    ST_EMPTY_HISTORY, ST_CAPACITY, ST_INTERNAL
} StatusCode;

typedef struct {
    char cmd[16];
    char args[MAX_ARGS][MAX_ARG_LEN];
    int argc;
} Command;

typedef struct {
    int blank;
    int exit;
    Command command;
} Lexed;

typedef struct {
    char key[16];
    char val[24];
} Option;

typedef struct {
    Option items[MAX_ARGS];
    int count;
} Options;

typedef struct {
    int64_t id;
    int64_t value;
    char group[16];
    char tag[16];
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
    int64_t revision;
} Registry;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
    int64_t revision;
} Snapshot;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    int64_t count;
    int64_t min;
    int64_t max;
    int64_t range;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t mode;
} Stats;

StatusCode lex_line(const char *raw, Lexed *out);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high,
                         StatusCode error, int64_t *out);
StatusCode lex_options(const Command *command, const char *allowed[],
                       int allowed_count, Options *out);
const Option *lex_option(const Options *options, const char *key);
const char *lex_status_name(StatusCode status);

StatusCode dom_require_token(const char *text, StatusCode error, char *dst, size_t cap);
StatusCode dom_make_record(const char *id_text, const char *group,
                           const char *value_text, const char *tag, Record *out);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
int reg_find(const Registry *reg, int64_t id);
const Record *reg_get(const Registry *reg, int64_t id);
StatusCode reg_add(Registry *reg, const Record *record);
void reg_update(Registry *reg, const Record *record);
void reg_remove(Registry *reg, int64_t id);
int reg_ordered(const Registry *reg, Record *out);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);

StatusCode jrn_capture(Registry *reg, Journal *journal);
int jrn_rollback(Registry *reg, Journal *journal, int steps);

StatusCode ops_handle(Registry *reg, Journal *journal, const Command *command,
                      char *line, size_t cap);

StatusCode srch_filter(Registry *reg, const Command *command);
StatusCode srch_leaderboard(Registry *reg, const Command *command);

Stats met_stats(const Record *records, int count);
StatusCode met_summary(Registry *reg, const Command *command);

#endif
