#ifndef P441_COMMON_H
#define P441_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN_LEN 64
#define MAX_WORD_LEN 32
#define MAX_ARGS 12
#define MAX_PROGRESS 100
#define MAX_BUDGET 100000000
#define MAX_DUE 100000
#define MAX_TASKS 100000
#define MAX_LIMIT 1000
#define STALL_LIMIT 25

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char pid[MAX_WORD_LEN + 1];
    char title[MAX_WORD_LEN + 1];
    char owner[MAX_WORD_LEN + 1];
    char status[8];
    int64_t progress;
    int64_t budget;
    int64_t due;
    int64_t tasks;
} Project;

typedef struct {
    char key[MAX_TOKEN_LEN + 1];
    char value[MAX_TOKEN_LEN + 1];
} Arg;

typedef struct {
    Arg items[MAX_ARGS];
    int count;
} Args;

typedef struct {
    bool blank;
    char verb[20];
    Args args;
    char error[24];
} Parsed;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} OutBuf;

bool lex_line(const char *line, Parsed *parsed);
const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);
const char *require_keys(const Args *args, const char *const *required, int required_count,
                         const char *const *optional, int optional_count);
bool parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool parse_word(const char *text, size_t max_len, char *out, size_t out_size);

Project dom_build(const char *pid, const char *title, const char *owner,
                  int64_t budget, int64_t due);
int64_t dom_risk(const Project *project);
void dom_render(const Project *project, char *buffer, size_t capacity);
bool dom_status_valid(const char *value);
bool dom_stalled(const Project *project);

typedef struct {
    Project **items;
    int count;
    int capacity;
} Registry;

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Project *project);
Project *reg_get(Registry *reg, const char *pid);
bool reg_remove(Registry *reg, const char *pid);
bool reg_contains(const Registry *reg, const char *pid);
int reg_count(const Registry *reg);
void reg_restore(Registry *reg, const Project *state, int state_count);
Project *reg_clone_all(const Registry *reg, int *out_count);
Project **reg_sorted(const Registry *reg, int *out_count);
void reg_status_counts(const Registry *reg, int64_t counts[3]);

typedef struct {
    char verb[20];
    char pid[MAX_WORD_LEN + 1];
    Project *snapshot;
    int snapshot_count;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *verb, const char *pid,
                      Project *snapshot, int snapshot_count);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int count, Project **state, int *state_count);

const char *ops_register(Registry *reg, Journal *journal, const Args *args, OutBuf *out);
const char *ops_update(Registry *reg, Journal *journal, const Args *args, OutBuf *out);
const char *ops_remove(Registry *reg, Journal *journal, const Args *args, OutBuf *out);
const char *ops_rollback(Registry *reg, Journal *journal, const Args *args, OutBuf *out);

const char *srch_filter(const Registry *reg, const Args *args, OutBuf *out);
void met_report(const Registry *reg, OutBuf *out);

void out_init(OutBuf *out);
void out_reset(OutBuf *out);
void out_line(OutBuf *out, const char *line);
void out_free(OutBuf *out);

#endif
