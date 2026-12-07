#ifndef APP_H
#define APP_H

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 256
#define MAX_FRAMES 64
#define MAX_PLACEMENTS 256
#define UNDO_DEPTH 64
#define MAX_ID 1000000
#define MAX_TOKENS 16

typedef struct {
    int w;
    int h;
} Image;

typedef struct {
    int border;
} Frame;

typedef struct {
    int pid;
    int iid;
    int fid;
    int x;
    int y;
    int w;
    int h;
} Placement;

typedef struct {
    int canvas_w;
    int canvas_h;
    Image images[MAX_IMAGES];
    int image_ids[MAX_IMAGES];
    int image_count;
    Frame frames[MAX_FRAMES];
    int frame_ids[MAX_FRAMES];
    int frame_count;
    Placement places[MAX_PLACEMENTS];
    int place_ids[MAX_PLACEMENTS];
    int place_count;
} State;

typedef struct {
    State *stack;
    int depth;
    int count;
} History;

void state_init(State *state);
bool state_has_canvas(const State *state);
long state_area(const State *state);
void state_clone(State *dest, const State *src);
void state_restore(State *state, const State *snap);
int find_image(const State *state, int iid);
int find_frame(const State *state, int fid);
int find_place(const State *state, int pid);
int area_of(const Placement *place);
int matte_of(const Placement *place, int border);
int border_of(const State *state, int fid);

void history_init(History *hist, int depth);
void history_push(History *hist, const State *state);
bool history_last(const History *hist, State *out);
bool history_pop(History *hist);
int history_size(const History *hist);
bool history_is_empty(const History *hist);

int tokenize(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *token, int *out);
bool int_args(char *tokens[], int count, int expected, int *out);

bool cmd_canvas(State *state, History *hist, char *args[], int argc,
                const char **err);
bool cmd_image(State *state, History *hist, char *args[], int argc,
               const char **err);
bool cmd_frame(State *state, History *hist, char *args[], int argc,
               const char **err);
bool cmd_place(State *state, History *hist, char *args[], int argc,
               const char **err);
bool cmd_geom(State *state, History *hist, char *args[], int argc,
              const char **err);
bool cmd_drop(State *state, History *hist, char *args[], int argc,
              const char **err);
bool cmd_undo(State *state, History *hist, char *args[], int argc,
              const char **err);

bool cmd_list(const State *state, char *args[], int argc, const char **err);
bool cmd_rank(const State *state, char *args[], int argc, const char **err);
bool cmd_stats(const State *state, char *args[], int argc, const char **err);

#endif
