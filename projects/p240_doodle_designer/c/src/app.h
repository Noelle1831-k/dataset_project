#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LAYERS 128
#define MAX_STROKES 1024
#define MAX_HISTORY 64
#define NAME_SIZE 128

typedef struct {
    int id;
    char name[NAME_SIZE];
} Layer;

typedef struct {
    int id;
    int layer;
    int x1;
    int y1;
    int x2;
    int y2;
    int width;
    int opacity;
    int color;
    long long ink;
} Stroke;

typedef struct {
    int width;
    int height;
    Layer layers[MAX_LAYERS];
    int layer_count;
    Stroke strokes[MAX_STROKES];
    int stroke_count;
} Snapshot;

typedef struct {
    Snapshot current;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Doodle;

int parse_int(const char *token, int minimum, int maximum, int *out);
int parse_color(const char *token, int *out);
void color_text(int value, char *out);
int split_line(char *line, char *parts[], int capacity);

Doodle *doodle_new(int width, int height);
void doodle_free(Doodle *doodle);
void doodle_reset(Doodle *doodle);
int layer_index(const Doodle *doodle, int layer_id);
Layer *find_layer(Doodle *doodle, int layer_id);
Stroke *find_stroke(Doodle *doodle, int stroke_id);

const char *add_layer(Doodle *doodle, int layer_id, const char *name);
const char *move_layer(Doodle *doodle, int layer_id, int position);
const char *drop_layer(Doodle *doodle, int layer_id);
const char *draw_stroke(Doodle *doodle, int stroke_id, int layer_id, int x1,
                        int y1, int x2, int y2, int width, int opacity,
                        int color);
const char *erase_stroke(Doodle *doodle, int stroke_id);

void remember(Doodle *doodle);
const char *undo(Doodle *doodle);
int depth(const Doodle *doodle);

void stroke_line(const Stroke *stroke);
void get_stroke(Doodle *doodle, int stroke_id);
void layer_view(Doodle *doodle, int layer_id);
void list_view(Doodle *doodle);

int rank_limit(const Doodle *doodle, int limit);
void rank_line(int position, const Stroke *stroke);
void rank_view(Doodle *doodle, int limit);

void stats_view(Doodle *doodle);
void histogram_view(Doodle *doodle, int buckets);

#endif
