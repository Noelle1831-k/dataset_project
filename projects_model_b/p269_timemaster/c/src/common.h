#ifndef TIMEMASTER_COMMON_H
#define TIMEMASTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TASKS 1000
#define MAX_ARGS 8
#define MAX_TID 17
#define MAX_NAME 25
#define JRN_MAX 4096
#define NO_DEADLINE 10001
#define TASK_PENDING "pending"
#define TASK_ACTIVE "active"
#define TASK_DONE "done"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    FC_NONE = 0,
    FC_SYNTAX,
    FC_ARG,
    FC_INIT,
    FC_DUP,
    FC_NOT_FOUND,
    FC_CAPACITY,
    FC_STATE,
    FC_FULL,
    FC_DONE,
    FC_RANGE,
    FC_CMD,
    FC_INTERNAL
} FaultCode;

typedef struct {
    char verb[16];
    char keys[MAX_ARGS][16];
    char values[MAX_ARGS][48];
    int argc;
} Command;

typedef struct {
    char tid[MAX_TID];
    char name[MAX_NAME];
    int64_t duration;
    int64_t priority;
    int64_t deadline;
    int64_t progress;
    int64_t seq;
} Task;

typedef struct {
    int64_t pending;
    int64_t active;
    int64_t done;
    int64_t planned;
    int64_t used;
} Totals;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    int64_t budget;
    int64_t seq;
    bool initialized;
} Registry;

typedef enum {
    JR_ADD = 1,
    JR_PROGRESS,
    JR_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    char tid[MAX_TID];
    int64_t previous;
    int index;
    Task task;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX];
    int length;
} Journal;

StatusCode lex_decode_i64(const char *text, int64_t *value);
FaultCode lex_parse_line(const char *raw, Command *command, bool *blank);
bool lex_has_key(const Command *command, const char *key);
const char *lex_get_value(const Command *command, const char *key,
                          const char *fallback);
FaultCode lex_require_keys(const Command *command,
                           const char *const allowed[], int allowed_count,
                           const char *const required[], int required_count);
const char *lex_fault_name(FaultCode code);

bool dom_id_valid(const char *value);
bool dom_name_valid(const char *value);
FaultCode dom_task_init(Task *task, const char *tid, const char *name,
                        int64_t duration, int64_t priority,
                        int64_t deadline, int64_t seq);
const char *dom_status(const Task *task);
int64_t dom_score(const Task *task);
int64_t dom_effective_deadline(const Task *task);
void dom_copy(Task *target, const Task *source);

void reg_reset(Registry *registry, int64_t budget);
Task *reg_find(Registry *registry, const char *tid);
void reg_add(Registry *registry, const Task *task);
int reg_remove(Registry *registry, Task *task);
void reg_insert(Registry *registry, int index, const Task *task);
void reg_totals(const Registry *registry, Totals *totals);
int reg_collect(Registry *registry, const char *status, Task **output, int cap);

FaultCode ops_init(Registry *registry, Journal *journal, const Command *command,
                   char *out, size_t cap);
FaultCode ops_add(Registry *registry, Journal *journal, const Command *command,
                  char *out, size_t cap);
FaultCode ops_progress(Registry *registry, Journal *journal,
                       const Command *command, char *out, size_t cap);
FaultCode ops_remove(Registry *registry, Journal *journal,
                     const Command *command, char *out, size_t cap);
FaultCode ops_rollback(Registry *registry, Journal *journal,
                       const Command *command, char *out, size_t cap);

void jrn_clear(Journal *journal);
void jrn_record_add(Journal *journal, const char *tid);
void jrn_record_progress(Journal *journal, const char *tid, int64_t previous);
void jrn_record_remove(Journal *journal, const Task *task, int index);
void jrn_rollback(Registry *registry, Journal *journal, int64_t steps);

FaultCode srch_filter(Registry *registry, const Command *command);
void met_report(const Registry *registry);

#endif
