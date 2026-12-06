#ifndef APP_H
#define APP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 64
#define MAX_ID 32
#define MAX_EXERCISES 512
#define MAX_USERS 128
#define MAX_PLANS 1024
#define MAX_ITEMS 8
#define MAX_HISTORY 4096

typedef struct {
    char id[MAX_ID + 1];
    char name[MAX_ID + 1];
    char category[16];
    char equipment[16];
    int minutes;
    int intensity;
    int calories;
    int popularity;
} Exercise;

typedef struct {
    char id[MAX_ID + 1];
    char goal[16];
    char equipment[16];
    int level;
    int max_minutes;
    int sessions;
    int total_minutes;
    int total_calories;
} User;

typedef struct {
    char id[MAX_ID + 1];
    int minutes;
    int intensity;
} PlanItem;

typedef struct {
    char id[MAX_ID + 1];
    char user_id[MAX_ID + 1];
    PlanItem items[MAX_ITEMS];
    int item_count;
    int minutes;
    int calories;
    bool completed;
} Plan;

typedef struct {
    char kind[16];
    char id[MAX_ID + 1];
    char plan_id[MAX_ID + 1];
    int minutes;
    int intensity;
    int calories;
    Exercise old_exercise;
    User old_user;
    bool old_user_valid;
    char item_ids[MAX_ITEMS][MAX_ID + 1];
    int item_count;
} Action;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    User users[MAX_USERS];
    int user_count;
    Plan plans[MAX_PLANS];
    int plan_count;
    Action history[MAX_HISTORY];
    int history_count;
} App;

typedef struct {
    int exercises;
    int users;
    int plans;
    int completed;
    int minutes;
    int calories;
} Counts;

void copy_text(char *dest, size_t size, const char *source);
void init_app(App *app);
Exercise *find_exercise(App *app, const char *id);
User *find_user(App *app, const char *id);
Plan *find_plan(App *app, const char *id);
void remove_exercise(App *app, const char *id);
void remove_user(App *app, const char *id);
void remove_plan(App *app, const char *id);
Counts global_counts(const App *app);
int split_line(const char *line, char tokens[][MAX_TOKEN], int cap);
bool parse_integer(const char *text, int *value);
bool valid_id(const char *text);
const char *parse_exercise(char tokens[][MAX_TOKEN], int count, int start, Exercise *out);
const char *parse_profile(char tokens[][MAX_TOKEN], int count, int start, User *out);
int equipment_tier(const char *name);
int goal_bonus(const char *goal, const char *category);
int candidate_score(const Exercise *item, const User *user);
int build_route(const App *app, const User *user, PlanItem *items);
int ranked_exercises(const App *app, int count, bool has_category, const char *category, Exercise *out);
const char *add_exercise(App *app, const Exercise *values);
const char *update_exercise(App *app, const char *id, int minutes, int intensity, int calories);
const char *delete_exercise(App *app, const char *id);
const char *set_profile(App *app, const User *values);
const char *generate_plan(App *app, const char *uid, const char *plan_id, Plan *out);
const char *log_plan(App *app, const char *uid, const char *plan_id, int actual, int *earned);
bool can_record(const App *app);
void record_action(App *app, const Action *action);
const char *undo_action(App *app, char kind[16], char id[MAX_ID + 1]);
void print_exercise_list(const App *app, bool has_category, const char *category);
void print_profile(const User *user);
void print_plan(const Plan *plan);
void print_global_stats(const App *app);
bool print_user_stats(const App *app, const char *uid);
void print_top(const Exercise *items, int count);
#endif
