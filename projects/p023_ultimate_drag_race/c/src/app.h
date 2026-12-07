#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_CARS 64
#define MAX_HISTORY 64
#define MAX_ID_LEN 15
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 32
#define MAX_OUT_LINES 8
#define MAX_LINE_LEN 256
#define BOOST_TICKS 3
#define MAX_NITRO 5

typedef struct {
    char id[MAX_ID_LEN + 1];
    int accel;
    int top_speed;
    int nitro;
    int best;
    int wins;
    int races;
} Car;

typedef struct {
    int ia;
    int ib;
    char a[MAX_ID_LEN + 1];
    char b[MAX_ID_LEN + 1];
    int pos_a;
    int pos_b;
    int spd_a;
    int spd_b;
    int boost_a;
    int boost_b;
    int ticks;
    int active;
    char winner[MAX_ID_LEN + 1];
    int time;
} Race;

typedef struct {
    int track_len;
    Car cars[MAX_CARS];
    int car_count;
    Race race;
    int has_race;
    int races_done;
} Engine;

typedef struct {
    Engine state;
    char label[MAX_ID_LEN + 1];
} HistoryEntry;

typedef struct {
    Engine engine;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} App;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    int count;
} Tokens;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} Output;

void out_reset(Output *out);
void out_add(Output *out, const char *fmt, ...);
int split_tokens(const char *line, Tokens *tokens);
void copy_args(const Tokens *tokens, Tokens *args);
void upper_command(const char *src, char *dst);
int parse_int_token(const char *tok, long long *value);
int parse_range(const char *tok, int lo, int hi, int *value);
int is_valid_id(const char *tok);

void car_init(Car *car, const char *id, int accel, int top_speed, int nitro);
void race_init(Race *race, int ia, int ib, const char *a, const char *b);
void engine_init(Engine *eng);
int find_car(const Engine *eng, const char *cid);
Car *get_car(Engine *eng, const char *cid);
void clone_engine(const Engine *src, Engine *dst);
void restore_engine(Engine *dst, const Engine *src);

void do_init(App *app, const Tokens *args, Output *out);
void do_car(App *app, const Tokens *args, Output *out);
void do_race(App *app, const Tokens *args, Output *out);
void do_nitro(App *app, const Tokens *args, Output *out);
void apply_tick(App *app, Race *race);
int resolve_finish(App *app, Race *race);
void do_step(App *app, const Tokens *args, Output *out);

void push_snapshot(App *app, const char *label);
void drop_snapshot(App *app);
int undo_last(App *app, char *label);
int history_depth(const App *app);

void format_lane(const App *app, const Race *race, int lane, char *buf);
void do_state(App *app, const Tokens *args, Output *out);

void do_rank(App *app, const Tokens *args, Output *out);

void do_stats(App *app, const Tokens *args, Output *out);

void dispatch(App *app, const Tokens *tokens, Output *out);

#endif
