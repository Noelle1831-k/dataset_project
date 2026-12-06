#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_USERS 16
#define MAX_LOGS 256
#define MAX_HIST 64
#define MAX_TOKENS 16
#define MIN_DURATION 60
#define MAX_DURATION 900
#define DATE_LEN 11
#define UID_LEN 17
#define NAME_LEN 25

#define KIND_CREATE 1
#define KIND_DELETE 2
#define KIND_UPDATE 3

#define FIELD_BED 1
#define FIELD_WAKE 2
#define FIELD_QUALITY 3
#define FIELD_CAFFEINE 4
#define FIELD_EXERCISE 5
#define FIELD_DATE 6

#define SORT_DATE 0
#define SORT_DUR 1
#define SORT_QUALITY 2
#define SORT_SCORE 3

typedef struct {
    int lid;
    char date[DATE_LEN];
    int bed;
    int wake;
    int quality;
    int caffeine;
    int exercise;
} Log;

typedef struct {
    int kind;
    int lid;
    int field;
    int has_snap;
    Log snap;
} Action;

typedef struct {
    char uid[UID_LEN];
    char name[NAME_LEN];
    int target;
    int chrono;
    Log logs[MAX_LOGS];
    int nlogs;
    Action hist[MAX_HIST];
    int nhist;
} User;

typedef struct {
    User users[MAX_USERS];
    int nusers;
} World;

typedef struct {
    int avg_dur;
    int avg_q;
    int avg_score;
    int avg_bed;
    int count;
} AverageSet;

/* parser.c */
int tokenize(char *line, char **toks, int max_tokens);
int parse_int(const char *text, int *out);
int parse_uid(const char *text, char *out);
int parse_name(const char *text, char *out);
int parse_date(const char *text, char *out);
int parse_chrono(const char *text, int *out);
int parse_field(const char *text, int *out);
int parse_sort(const char *text, int *out);
int parse_order(const char *text, int *out);
int clamp_value(int value, int low, int high);

/* store.c */
int norm_duration(int bed, int wake);
int chrono_ideal(int chrono);
void copy_log(const Log *src, Log *dst);
int read_field(const Log *log, int field);
void write_field(Log *log, int field, int value);
int date_ordinal(const char *date);
int max_streak(const User *user);
void world_init(World *world);
User *find_user(World *world, const char *uid);
User *register_user(World *world, const char *uid, const char *name, int target, int chrono);
int index_of(const User *user, int lid);
Log *find_log(User *user, int lid);

/* history.c */
void record_action(User *user, const Action *action);
int revert_action(User *user, const Action *action);
void handle_undo(World *world, char **toks, int ntok);

/* mutations.c */
void handle_user(World *world, char **toks, int ntok);
void handle_log(World *world, char **toks, int ntok);
void handle_upd(World *world, char **toks, int ntok);
void handle_del(World *world, char **toks, int ntok);

/* ranking.c */
int bed_distance(int bed, int ideal);
int log_score(const User *user, const Log *log);
int user_average(const User *user);
int ranked_users(const World *world, User **rows, int max_rows);
void handle_rank(World *world, char **toks, int ntok);

/* query.c */
int compare_logs(const User *user, const Log *left, const Log *right, int key);
int ordered_logs(const User *user, int key, int descending, Log **rows, int max_rows);
void handle_list(World *world, char **toks, int ntok);

/* analytics.c */
int isqrt_int(int value);
void compute_averages(const User *user, AverageSet *out);
int bed_spread(const User *user, int mean_bed);
const Log *best_log(const User *user, int *best_score);
void handle_stats(World *world, char **toks, int ntok);
void handle_rec(World *world, char **toks, int ntok);

#endif
