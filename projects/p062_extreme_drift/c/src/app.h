#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 64
#define MAX_RUNS 512
#define MAX_HISTORY 1024
#define MAX_ANGLES 5
#define ID_LEN 17

enum ActionKind {
    ACT_ADD = 1,
    ACT_TUNE = 2,
    ACT_DELETE = 3,
    ACT_RUN = 4,
};

typedef struct {
    char id[ID_LEN];
    int power;
    int grip;
    int weight;
} Car;

typedef struct {
    char run_id[ID_LEN];
    char car_id[ID_LEN];
    long long score;
} Run;

typedef struct {
    int kind;
    char id[ID_LEN];
    char run_id[ID_LEN];
    Car old_car;
    Run *removed;
    int removed_count;
} Action;

typedef struct {
    char id[ID_LEN];
    long long best;
    int count;
} QueryRow;

typedef struct {
    int track_grip;
    int difficulty;
    int initialized;
    Car cars[MAX_CARS];
    int car_count;
    Run runs[MAX_RUNS];
    int run_count;
    Action history[MAX_HISTORY];
    int history_count;
} Session;

int split_line(char *line, char **tokens, int max_tokens);
int parse_int(const char *token, int *out);
int parse_bounded(const char *token, int low, int high, int *out);
int valid_id(const char *token);

void store_put_car(Session *session, const Car *car);
Car *store_find_car(Session *session, const char *car_id);
int store_remove_car(Session *session, const char *car_id, Car *out_car, Run **out_runs, int *out_count);
void store_restore_car(Session *session, const Car *car, const Run *runs, int run_count);
Run *store_find_run(Session *session, const char *run_id);
int store_add_run(Session *session, const Run *run);
int store_remove_run(Session *session, const char *run_id);

long long score_angles(const Car *car, const int *angles, int angle_count, int track_grip, int difficulty);
void mutation_add(Session *session, const char *car_id, int power, int grip, int weight);
void mutation_tune(Session *session, const char *car_id, int power, int grip, int weight);
void mutation_delete(Session *session, const char *car_id);
void mutation_run(Session *session, const char *run_id, const char *car_id, const int *angles, int angle_count);

void history_record_add(Session *session, const char *car_id);
void history_record_tune(Session *session, const char *car_id, const Car *old_car);
void history_record_delete(Session *session, const char *car_id, const Car *car, Run *runs, int run_count);
void history_record_run(Session *session, const char *run_id);
void history_clear(Session *session);
int history_undo(Session *session, int steps);

long long query_best(Session *session, const char *car_id, int *run_count);
int query_collect(Session *session, long long min_score, QueryRow *rows, int row_cap);
long long query_leader(Session *session, char *out_id, int id_cap);

void ranking_print_top(Session *session, int limit, long long min_score);
void analytics_print_stats(Session *session);

#endif
