#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_WORD 41
#define MAX_SYMPTOMS 16
#define MAX_CANDIDATES 5
#define MAX_TOKENS 32

typedef struct {
    char cond_id[MAX_WORD];
    char name[MAX_WORD];
    int severity;
    int cost;
    char symptoms[MAX_SYMPTOMS][MAX_WORD];
    int symptom_count;
} Condition;

typedef struct {
    char cond_id[MAX_WORD];
    int score;
} CaseMatch;

typedef struct {
    char case_id[MAX_WORD];
    char patient[MAX_WORD];
    char symptoms[MAX_SYMPTOMS][MAX_WORD];
    int symptom_count;
    CaseMatch matches[MAX_CANDIDATES];
    int match_count;
} CaseRecord;

typedef struct {
    Condition *conditions;
    size_t size;
    size_t capacity;
    CaseRecord *cases;
    size_t case_size;
    size_t case_capacity;
    int case_counter;
} Store;

typedef struct {
    int seq;
    char kind[MAX_WORD];
    char entity[MAX_WORD];
    int has_before;
    Condition before;
} Action;

typedef struct {
    Action *actions;
    size_t size;
    size_t capacity;
    int next_seq;
} History;

typedef struct {
    const Condition *condition;
    int match;
} Ranked;

const char *parse_int(const char *text, int low, int high, int *out);
const char *parse_word(const char *text, char *out);
const char *parse_csv(const char *text, char **out, int *count);
const char *parse_severity(const char *text, int *out);
const char *parse_cost(const char *text, int *out);
const char *parse_case_id(const char *text, char *out);

void store_init(Store *store);
void store_free(Store *store);
int store_find(const Store *store, const char *cond_id);
Condition *store_get(const Store *store, const char *cond_id);
int store_put(Store *store, const Condition *condition);
int store_delete(Store *store, const char *cond_id);
void store_next_case_id(Store *store, char *out);
int store_add_case(Store *store, const CaseRecord *item);
int store_remove_case(Store *store, const char *case_id);

void condition_clear(Condition *condition);
void case_clear(CaseRecord *item);
const char *condition_from_args(char **args, int nargs, Condition *out);

const char *cmd_add(Store *store, History *history, char **args, int nargs);
const char *cmd_update(Store *store, History *history, char **args, int nargs);
const char *cmd_delete(Store *store, History *history, char **args, int nargs);
const char *cmd_analyze(Store *store, History *history, char **args, int nargs);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const char *kind, const char *entity,
                    const Condition *before);
int history_undo(History *history, Store *store, Action *out);
int history_recent(const History *history, int limit, Action *out, int max_out);

const char *cmd_list(Store *store, char **args, int nargs);

int overlap_count(char **left, int left_count, char **right, int right_count);
int score_sets(char **case_symptoms, int case_count, const Condition *condition,
               int *overlap);
int rank_conditions(const Store *store, char **symptoms, int symptom_count,
                    Ranked *out);

void print_global_stats(const Store *store);
void print_patient_stats(const Store *store, const char *patient);

const char *dispatch(Store *store, History *history, const char *command,
                     char **args, int nargs);

#endif
