#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 8
#define MAX_STORIES 64
#define MAX_STORY_SCENES 12
#define MAX_HISTORY 50
#define MAX_WORDS 5000
#define ID_LEN 16
#define TITLE_LEN 32

typedef struct Scene {
    char id[ID_LEN];
    char theme[ID_LEN];
    char character[ID_LEN];
    int words;
    int qcount;
    int difficulty;
} Scene;

typedef struct Story {
    char id[ID_LEN];
    char title[TITLE_LEN];
    int age_min;
    int age_max;
    int scene_count;
    int used;
    Scene scenes[MAX_STORY_SCENES];
} Story;

typedef struct State {
    Story stories[MAX_STORIES];
} State;

typedef struct History {
    State *snapshots;
    int depth;
    int capacity;
} History;

typedef struct RankRow {
    char id[ID_LEN];
    int score;
    int words;
} RankRow;

typedef struct FindRow {
    char story[ID_LEN];
    char scene[ID_LEN];
    int words;
} FindRow;

void copy_text(char *dst, size_t cap, const char *src);
int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]);
int parse_int(const char *tok, int lo, int hi, int *out);
int valid_id(const char *tok);
int valid_title(const char *tok);
int valid_theme(const char *tok);
int valid_character(const char *tok);
int theme_weight(const char *theme, int *weight);
int char_weight(const char *character, int *weight);

void state_init(State *state);
Story *get_story(State *state, const char *story_id);
Scene *get_scene(Story *story, const char *scene_id);
int scene_count(const Story *story);
Story *store_add_story(State *state);
Scene *store_add_scene(Story *story);
void drop_scene(Story *story, const char *scene_id);

void history_init(History *history);
void history_free(History *history);
void push_history(History *history, const State *state);
int undo_history(History *history, State *state);

const char *cmd_create(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]);
const char *cmd_add(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]);
const char *cmd_edit(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]);
const char *cmd_quiz(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]);
const char *cmd_remove(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]);

int total_words(const Story *story);
int quiz_points(const Story *story);
int theme_points(const Story *story);
int find_scenes(const State *state, const char *theme, int min_words, FindRow *rows, int limit);

int readiness(const Story *story);
int rank_stories(const State *state, int limit, RankRow *rows);
int compare_rank(const void *left, const void *right);
int compare_find(const void *left, const void *right);

int word_median(const int *words, int count);
const char *stats_line(const Story *story);

const char *dispatch(State *state, History *history, int argc, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]);
int main(void);

#endif
