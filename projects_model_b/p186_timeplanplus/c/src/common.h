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

#define MAX_TASKS 128
#define MAX_HABITS 64
#define MAX_SLOTS 32
#define MAX_PAIRS 16
#define KEY_CAP 24
#define VAL_CAP 128
#define OUT_ROWS 160
#define OUT_COLS 200
#define LINE_CAP 4096

#define MAX_SLOT_START 1439
#define DAY_MINUTES 1440
#define MAX_SLOT_MINUTES 240

typedef struct DomTask {
    char id[17];
    char title[25];
    int64_t priority;
    int64_t estimate;
    int64_t deadline;
    int64_t done;
} DomTask;

typedef struct DomHabit {
    char id[17];
    int64_t target;
    int64_t checks;
    int64_t streak;
    int64_t best;
} DomHabit;

typedef struct DomSlot {
    char task_id[17];
    int64_t start;
    int64_t minutes;
} DomSlot;

typedef struct Registry {
    DomTask tasks[MAX_TASKS];
    int n_tasks;
    DomHabit habits[MAX_HABITS];
    int n_habits;
    DomSlot slots[MAX_SLOTS];
    int n_slots;
} Registry;

typedef Registry Snapshot;

typedef struct Journal {
    Snapshot *items;
    int len;
    int cap;
    int64_t depth;
} Journal;

typedef struct OutBuf {
    char lines[OUT_ROWS][OUT_COLS];
    int n;
} OutBuf;

typedef struct LexPairs {
    char key[MAX_PAIRS][KEY_CAP];
    char val[MAX_PAIRS][VAL_CAP];
    int n;
} LexPairs;

/* lexer.c */
bool lex_parse_pairs(const char *text, LexPairs *pairs);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_has(const LexPairs *pairs, const char *key);
const char *lex_get(const LexPairs *pairs, const char *key);
bool lex_required(const LexPairs *pairs, const char *names);
bool lex_allowed(const LexPairs *pairs, const char *names);
bool lex_valid_id(const char *raw);
bool lex_valid_title(const char *raw);

/* domain.c */
const char *task_status(const DomTask *task);
bool task_is_open(const DomTask *task);
bool task_is_done(const DomTask *task);
int64_t task_ratio_bp(const DomTask *task);
void habit_record(DomHabit *habit, const char *action);
int64_t slot_end(const DomSlot *slot);

/* registry.c */
void registry_init(Registry *reg);
int find_task(const Registry *reg, const char *id);
int find_habit(const Registry *reg, const char *id);
const DomSlot *find_overlap(const Registry *reg, int64_t start, int64_t end);
bool add_task(Registry *reg, const DomTask *task);
bool add_habit(Registry *reg, const DomHabit *habit);
bool add_slot(Registry *reg, const char *task_id, int64_t start, int64_t minutes);
void remove_task(Registry *reg, int task_index);
void out_init(OutBuf *out);
void out_add(OutBuf *out, const char *line);
void out_error(OutBuf *out, const char *code);

/* journal.c */
void journal_init(Journal *journal);
void journal_free(Journal *journal);
bool journal_push(Journal *journal, const Registry *reg);
bool journal_undo(Journal *journal, Registry *reg, int64_t steps);

/* ops.c */
void op_task(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out);
void op_slot(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out);
void op_progress(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out);
void op_habit(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out);
void op_rollback(Registry *reg, Journal *journal, const LexPairs *pairs, OutBuf *out);

/* search.c */
void op_query(const Registry *reg, const LexPairs *pairs, OutBuf *out);

/* metrics.c */
void op_report(const Registry *reg, const LexPairs *pairs, OutBuf *out);

#endif
