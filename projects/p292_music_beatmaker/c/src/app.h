#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HITS 128
#define MAX_HISTORY 128
#define MAX_TOKENS 16
#define MAX_ID 21
#define MAX_SOUND 17
#define KIND_ADD 1
#define KIND_SET 2
#define KIND_DEL 3

typedef struct {
    char id[MAX_ID];
    char sound[MAX_SOUND];
    int step;
    int vel;
} Hit;

typedef struct {
    int kind;
    char id[MAX_ID];
    Hit old;
    bool has_old;
} UndoRec;

typedef struct {
    int hits;
    int sounds;
    int steps;
    int total_vel;
    int mean_vel;
    int median_vel;
    int min_step;
    int max_step;
    int density_bp;
} Stats;

typedef struct {
    Hit hit;
    int score;
} RankEntry;

typedef struct {
    int rank;
    char id[MAX_ID];
    int score;
} RankRow;

typedef struct {
    int bpm;
    int swing;
    int grid;
    Hit hits[MAX_HITS];
    int hit_count;
    UndoRec history[MAX_HISTORY];
    int history_count;
} App;

void copy_text(char *dest, size_t cap, const char *src);
App make_app(void);
Hit *find_hit(App *app, const char *id);
int put_hit(App *app, const Hit *hit);
int drop_hit(App *app, const char *id);
int distinct_sounds(const App *app);
int distinct_steps(const App *app);

int split_line(char *line, char *tokens[], int max_tokens);
int parse_int_strict(const char *token, int *value);
int is_id(const char *token);
int is_sound(const char *token);
int is_field(const char *token);
int bounded(const char *token, int low, int high, int *value);

void push_undo(App *app, int kind, const char *id, const Hit *old);
int undo_last(App *app, UndoRec *record);
int history_depth(const App *app);

const char *add_hit(App *app, const char *id, const char *sound, int step, int vel);
const char *set_hit(App *app, const char *id, const char *field,
                    const char *sound_value, int number_value);
const char *delete_hit(App *app, const char *id);
void change_config(App *app, int bpm, int swing, int grid);

int matches_sound(const Hit *hit, const char *sound);
int in_range(const Hit *hit, int low, int high);
int query_hits(const App *app, const char *sound, int low, int high, Hit *out);
int count_steps(const App *app, const char *sound, int low, int high);

int score_event(const App *app, const Hit *hit);
int top_ranked(const App *app, int limit, RankRow *rows);

Stats compute_stats(const App *app);
void format_stats(const Stats *stats, char *out, size_t cap);

#endif
