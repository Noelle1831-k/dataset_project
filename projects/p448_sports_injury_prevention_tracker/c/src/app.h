#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_CAP 32
#define TOKEN_CAP 16
#define MAX_EXERCISES 128
#define MAX_ATHLETES 1024
#define MAX_INJURIES 4096
#define MAX_HISTORY 200
#define MAX_PLAN 128

typedef struct {
  char aid[ID_CAP];
  char name[ID_CAP];
  char sport[ID_CAP];
  int age;
  int level;
  int plan_secs;
  int plan_value;
} Athlete;

typedef struct {
  char eid[ID_CAP];
  char name[ID_CAP];
  char sport[ID_CAP];
  int secs;
  int load;
} Exercise;

typedef struct {
  char iid[ID_CAP];
  char aid[ID_CAP];
  char kind[ID_CAP];
  int severity;
  int days;
  int recovery;
} Injury;

typedef struct {
  int athlete_count;
  int exercise_count;
  int injury_count;
  Athlete athletes[MAX_ATHLETES];
  Exercise exercises[MAX_EXERCISES];
  Injury injuries[MAX_INJURIES];
} Store;

typedef struct {
  char kind[16];
  char id[ID_CAP];
  int prev1;
  int prev2;
} HistoryEntry;

typedef struct {
  int count;
  HistoryEntry entries[MAX_HISTORY];
} History;

typedef struct {
  int count;
  int avg_sev;
  int days;
  int avg_rec;
} Summary;

typedef struct {
  char ids[MAX_PLAN][ID_CAP];
  int count;
  int secs;
  int value;
} Plan;

// parser.c
int tokenize(char *line, char *tokens[], int max_tokens);
bool is_name(const char *token);
bool parse_int(const char *token, int low, int high, int *out);
void command_of(const char *token, char *out, int cap);

// store.c
Store *store_create(void);
void store_destroy(Store *state);
Athlete *get_athlete(Store *state, const char *aid);
Exercise *get_exercise(Store *state, const char *eid);
Injury *get_injury(Store *state, const char *iid);
int add_athlete(Store *state, const Athlete *athlete);
int add_exercise(Store *state, const Exercise *exercise);
int add_injury(Store *state, const Injury *injury);
void remove_athlete(Store *state, const char *aid);
void remove_exercise(Store *state, const char *eid);
void remove_injury(Store *state, const char *iid);
int injuries_of(Store *state, const char *aid, Injury **out, int cap);
int athletes_of(Store *state, const char *sport, Athlete **out, int cap);
int exercises_of(Store *state, const char *sport, Exercise **out, int cap);

// analytics.c
Summary summarize(Injury **records, int count);
int score_of(const Athlete *athlete, Injury **records, int count);
void cmd_stats(Store *state);

// ranking.c
Plan select_plan(Store *state, const Athlete *athlete, int budget);
void cmd_rank(Store *state, char *tokens[], int n);

// mutations.c
void cmd_athlete(Store *state, History *hist, char *tokens[], int n);
void cmd_exercise(Store *state, History *hist, char *tokens[], int n);
void cmd_injury(Store *state, History *hist, char *tokens[], int n);
void cmd_progress(Store *state, History *hist, char *tokens[], int n);
void cmd_routine(Store *state, History *hist, char *tokens[], int n);

// query.c
void cmd_status(Store *state, char *tokens[], int n);
void cmd_list(Store *state, char *tokens[], int n);

// history.c
void history_init(History *hist);
void history_push(History *hist, const HistoryEntry *entry);
bool history_pop(History *hist, HistoryEntry *out);
void history_clear(History *hist);
void undo(Store *state, History *hist);

// main.c
void dispatch(Store *state, History *hist, char *tokens[], int n);

#endif
