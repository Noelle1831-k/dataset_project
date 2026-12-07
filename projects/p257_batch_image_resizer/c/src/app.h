#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_IMAGES 256
#define MAX_HISTORY 128
#define MAX_TOKEN 32
#define MAX_ARGS 8
#define MAX_LINE 512

typedef struct {
    int image_id;
    char fmt[8];
    int src_w;
    int src_h;
    int box_w;
    int box_h;
    char mode[12];
    char algo[12];
    char status[12];
    int out_w;
    int out_h;
    long long out_bytes;
    long long saved;
} Image;

typedef struct {
    Image items[MAX_IMAGES];
    int count;
} ImageTable;

typedef struct {
    ImageTable table;
    char label[8];
} Snapshot;

typedef struct {
    ImageTable table;
    Snapshot history[MAX_HISTORY];
    int history_count;
} State;

typedef struct {
    char command[16];
    char argv[MAX_ARGS][MAX_TOKEN];
    int argc;
} ParsedCommand;

const char *parse_integer(const char *token, long long *out);
const char *parse_id(const char *token, int *out);
const char *parse_dimension(const char *token, int *out);
const char *parse_format(const char *token, char *out);
const char *parse_mode(const char *token, char *out);
const char *parse_algo(const char *token, char *out);
const char *parse_command(const char *line, ParsedCommand *out);
int is_mutation(const char *command);

State *state_create(void);
void state_free(State *state);
int table_find(const ImageTable *table, int image_id);
Image *table_at(ImageTable *table, int index);
const Image *table_at_const(const ImageTable *table, int index);
int table_insert(ImageTable *table, const Image *item);
int table_remove(ImageTable *table, int index);
void table_copy(ImageTable *dest, const ImageTable *source);
Image make_image(int image_id, const char *fmt, int src_w, int src_h,
                 int box_w, int box_h, int out_w, int out_h);
long long image_source_bytes(const Image *item);
long long image_estimate_bytes(const Image *item);

void plan_dimensions(int src_w, int src_h, int box_w, int box_h,
                     const char *mode, int *out_w, int *out_h);
const char *mutation_apply(State *state, const char *command,
                           const char *argv[], int argc,
                           char *result, size_t capacity);

void history_record(State *state, const char *label, const ImageTable *saved);
const char *history_undo(State *state, char *label, size_t capacity);
int history_depth(const State *state);

const char *query_list(State *state, const char *status);
void query_item_line(const Image *item);

const char *rank_print(State *state, long long limit);

void analytics_print(const State *state);

#endif
