#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 40
#define MAX_TOKEN 16
#define MAX_EX 512
#define MAX_USERS 64
#define MAX_SESSIONS 512
#define MAX_UNDO 1024
#define OUT_LINES 600
#define LINE_LEN 200

#define MUSCLE_COUNT 6
#define EQUIP_COUNT 5
#define GOAL_COUNT 3

typedef struct {
    char eid[NAME_LEN];
    char name[NAME_LEN];
    char muscle[NAME_LEN];
    char equip[NAME_LEN];
    int duration;
    int intensity;
    int cal;
} Exercise;

typedef struct {
    char ex_id[NAME_LEN];
    char muscle[NAME_LEN];
    int minutes;
    int calories;
} Session;

typedef struct {
    char uid[NAME_LEN];
    char goal[NAME_LEN];
    int level;
    int equip_mask;
    int max_duration;
    int total_min;
    int total_cal;
    int session_count;
    Session sessions[MAX_SESSIONS];
} User;

typedef struct {
    int kind;
    char key[NAME_LEN];
    Exercise ex;
    bool has_prev;
    char prev_goal[NAME_LEN];
    int prev_level;
    int prev_mask;
    int prev_duration;
} UndoRec;

typedef struct {
    Exercise exercises[MAX_EX];
    int exercise_count;
    User users[MAX_USERS];
    int user_count;
    UndoRec undo[MAX_UNDO];
    int undo_count;
    int seq;
} AppState;

typedef struct {
    char tokens[MAX_TOKEN][NAME_LEN];
    int count;
} Tokens;

typedef struct {
    char lines[OUT_LINES][LINE_LEN];
    int count;
} Lines;

extern const char *const MUSCLE_NAMES[MUSCLE_COUNT];
extern const char *const EQUIP_NAMES[EQUIP_COUNT];
extern const char *const GOAL_NAMES[GOAL_COUNT];

int tokenize_line(const char *line, Tokens *out);
bool is_word(const char *text);
bool parse_int(const char *text, int low, int high, int *out);
int equip_index(const char *name);
bool parse_equip_list(const char *text, int *mask);
int muscle_rank(const char *name);
void lines_reset(Lines *out);
void lines_add(Lines *out, const char *text);

Exercise *find_ex(AppState *state, const char *eid);
User *find_user(AppState *state, const char *uid);
bool has_equip(const User *user, const char *equip);
void remove_ex(AppState *state, const char *eid);

void cmd_ex(AppState *state, const Tokens *args, Lines *out);
void cmd_usr(AppState *state, const Tokens *args, Lines *out);
void cmd_log(AppState *state, const Tokens *args, Lines *out);
void cmd_del(AppState *state, const Tokens *args, Lines *out);

void revert(AppState *state, const UndoRec *rec, char *buf, size_t cap);
void cmd_undo(AppState *state, const Tokens *args, Lines *out);

void cmd_find(AppState *state, const Tokens *args, Lines *out);

void cmd_plan(AppState *state, const Tokens *args, Lines *out);

void cmd_stat(AppState *state, const Tokens *args, Lines *out);

#endif
