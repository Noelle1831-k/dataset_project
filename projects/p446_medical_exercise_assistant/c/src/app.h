#ifndef P446_APP_H
#define P446_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXERCISES 256
#define MAX_PRESCRIPTIONS 512
#define MAX_HISTORY 256
#define MAX_TOKENS 16
#define WORD_SIZE 33
#define CONDITION_SIZE 16
#define ACTION_SIZE 16
#define ERROR_SIZE 24

typedef struct {
    int id;
    char name[WORD_SIZE];
    char condition[CONDITION_SIZE];
    int difficulty;
    int target_reps;
    int target_minutes;
} Exercise;

typedef struct {
    char patient[WORD_SIZE];
    int exercise_id;
    int weekly_target;
    int sessions;
    int total_reps;
    int total_minutes;
} Prescription;

typedef struct {
    char action[ACTION_SIZE];
    int exercise_count;
    int prescription_count;
    Exercise exercises[MAX_EXERCISES];
    Prescription prescriptions[MAX_PRESCRIPTIONS];
} Snapshot;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    Prescription prescriptions[MAX_PRESCRIPTIONS];
    int prescription_count;
    Snapshot *history;
    int history_start;
    int history_count;
} Store;

typedef struct {
    int exercise_id;
    char name[WORD_SIZE];
    int score;
    int completion;
    int form;
    int duration;
} RankCard;

typedef enum {
    MUT_OK = 0,
    MUT_EXISTS,
    MUT_NOT_FOUND,
    MUT_DUPLICATE,
    MUT_FULL
} MutationResult;

int split_line(char *line, char **tokens, int capacity);
int parse_integer(const char *text, int low, int high, int *value);
int valid_word(const char *text, int maximum);
int valid_condition(const char *text);
int parse_exercise(char **tokens, int count, Exercise *exercise);

int store_init(Store *store);
Exercise *find_exercise(Store *store, int exercise_id);
Prescription *find_prescription(Store *store, const char *patient, int exercise_id);
int remove_prescription(Store *store, const char *patient, int exercise_id);
int patient_exists(Store *store, const char *patient);
int patient_count(Store *store);
int session_count(Store *store);

void history_capture(Store *store, const char *action);
int history_undo(Store *store, char action[ACTION_SIZE]);

MutationResult mutation_add(Store *store, const Exercise *exercise);
MutationResult mutation_update(Store *store, int exercise_id, int difficulty, int reps, int minutes);
MutationResult mutation_delete(Store *store, int exercise_id, int *removed);
MutationResult mutation_prescribe(Store *store, const char *patient, int exercise_id, int weekly);
MutationResult mutation_log(Store *store, const char *patient, int exercise_id, int reps, int minutes);

void query_print_list(Store *store, const char *condition);
int query_prescription_count(Store *store);
int query_patient_exists(Store *store, const char *patient);

int capped_percent(long long numerator, long long denominator);
void ranking_metrics(const Prescription *record, const Exercise *exercise,
                     int *completion, int *form, int *duration, int *score);
void ranking_print(Store *store, const char *patient);

int analytics_average(Store *store);
void analytics_print(Store *store);

#endif
