#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ITEMS 128
#define MAX_TOKENS 16
#define MAX_SNAPS 1024
#define CANVAS 12000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { FR_NONE = 0, FR_OAK, FR_GOLD, FR_FILM, FR_LINEN } Frame;

typedef struct {
    char id[17];
    int64_t native_w;
    int64_t native_h;
    Frame frame;
    int64_t x;
    int64_t y;
    int64_t scale_bp;
    int64_t layer;
    int64_t rotation;
    bool placed;
} Photo;

typedef struct { int64_t width, height, area; } Dims;

typedef struct {
    Photo items[MAX_ITEMS];
    int count;
} Registry;

typedef struct {
    int count;
    Registry states[MAX_SNAPS];
} Journal;

int lex_split(char *line, char *tokens[], int max_tokens);
bool lex_valid_id(const char *id);
bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value);
bool lex_field(char *token, char **key, char **value);
bool lex_frame(const char *token, Frame *frame);
const char *frame_name(Frame frame);
int64_t frame_border(Frame frame);
Dims dom_dims(const Photo *photo);
int64_t dom_visible_area(const Photo *photo);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Photo *photo);
bool reg_remove(Registry *reg, const char *id);
int reg_collect(const Registry *reg, Photo out[]);
int reg_placed(const Registry *reg);

int ops_register(Registry *reg, char *tokens[], int ntok);
int ops_place(Registry *reg, char *tokens[], int ntok);
int ops_update(Registry *reg, char *tokens[], int ntok);
int ops_remove(Registry *reg, char *tokens[], int ntok);

void jrn_init(Journal *journal, const Registry *reg);
void jrn_commit(Journal *journal, const Registry *reg);
int64_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *remaining);

int srch_run_filter(const Registry *reg, char *tokens[], int ntok);
void met_report(const Registry *reg);
