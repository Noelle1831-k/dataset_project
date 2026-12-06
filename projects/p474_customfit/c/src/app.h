#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 17
#define MAX_NAME 25
#define MAX_GOAL 16
#define MAX_PROFILES 128
#define MAX_EXERCISES 128
#define MAX_LOGS 1024
#define MAX_HISTORY 2048
#define MAX_TOKENS 16
#define MAX_PLAN_ITEMS 5

typedef struct {
    char uid[MAX_ID];
    int level;
    char goal[MAX_GOAL];
    int minutes;
} Profile;

typedef struct {
    char eid[MAX_ID];
    char name[MAX_NAME];
    char category[MAX_GOAL];
    int intensity;
    int duration;
} Exercise;

typedef struct {
    char uid[MAX_ID];
    char eid[MAX_ID];
    int day;
    int minutes;
} Log;

typedef struct {
    int kind;
    char uid[MAX_ID];
    int existed;
    Profile old_profile;
    char eid[MAX_ID];
    Log log;
} HistoryEntry;

typedef struct {
    Profile profiles[MAX_PROFILES];
    int profile_count;
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    Log logs[MAX_LOGS];
    int log_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Store;

typedef struct {
    char uid[MAX_ID];
    char category[MAX_GOAL];
} ListQuery;

typedef struct {
    char eid[MAX_ID];
    int duration;
} PlanItem;

typedef struct {
    char uid[MAX_ID];
    PlanItem items[MAX_PLAN_ITEMS];
    int count;
    int total;
    int rest_days;
} Plan;

typedef struct {
    char uid[MAX_ID];
    int sessions;
    int total;
    int average;
    int streak;
    int active_days;
    int cat_strength;
    int cat_cardio;
    int cat_mobility;
    char favorite_eid[MAX_ID];
    int favorite_minutes;
} Stats;

int parser_tokenize(char *line, char **tokens, int capacity);
int parser_valid_id(const char *token);
int parser_valid_name(const char *token);
int parser_int(const char *token, int *out);
int parser_in_range(const char *token, int low, int high, int *out);
int parser_profile(char **args, int argc, Profile *out, const char **error);
int parser_add(char **args, int argc, Exercise *out, const char **error);
int parser_log(char **args, int argc, Log *out, const char **error);
int parser_list(char **args, int argc, ListQuery *out, const char **error);

void store_init(Store *store);
Profile *store_find_profile(Store *store, const char *uid);
Exercise *store_find_exercise(Store *store, const char *eid);
Profile *store_require_profile(Store *store, const char *uid, const char **error);
Exercise *store_require_exercise(Store *store, const char *eid, const char **error);
void store_put_profile(Store *store, const Profile *profile);
int store_remove_profile(Store *store, const char *uid);
void store_put_exercise(Store *store, const Exercise *exercise);
int store_remove_exercise(Store *store, const char *eid);
int store_append_log(Store *store, const Log *log);
int store_remove_matching_log(Store *store, const Log *wanted);

void history_record_profile(Store *store, const Profile *spec, int existed, const Profile *old_profile);
void history_record_add(Store *store, const char *eid);
void history_record_log(Store *store, const Log *log);
int history_undo_last(Store *store, const char **kind, const char **error);

void mutations_save_profile(Store *store, const Profile *spec);
int mutations_add_exercise(Store *store, const Exercise *spec, const char **error);
int mutations_log_session(Store *store, const Log *spec, Log *saved, const char **error);

const char *query_category_of(Store *store, const char *eid);
int query_list(Store *store, const char *uid, const char *category, Log *out, int capacity, int *total);
int query_collect_for_user(Store *store, const char *uid, Log *out, int capacity);

int ranking_score(const Profile *profile, const Exercise *exercise);
void ranking_plan(Store *store, const Profile *profile, Plan *plan);

int analytics_longest_streak(const int *days, int count);
void analytics_compute(Store *store, const char *uid, Stats *stats);

#endif
