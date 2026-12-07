#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 256
#define MAX_ID 16
#define MAX_HIST 512
#define MAX_TOKENS 8
#define LINE_CAP 2048
#define OUT_CAP 32768

#define PITCH_MIN 0
#define PITCH_MAX 127
#define DUR_MIN 10
#define DUR_MAX 60000
#define VEL_MIN 1
#define VEL_MAX 127
#define SCALE_BONUS 1500

typedef struct {
    char id[MAX_ID];
    int pitch;
    int dur;
    int vel;
} Note;

typedef struct {
    const char *name;
    int tempo;
    unsigned int mask;
} Style;

extern const Style STYLES[5];
extern const int STYLE_COUNT;

typedef struct {
    Note events[MAX_EVENTS];
    int count;
    int style_idx;
} Store;

typedef struct {
    int kind;
    char sid[MAX_ID];
    char field[8];
    int old_v;
    int new_v;
    int pos;
    Note note;
    int has_note;
    int style_idx;
} Op;

typedef struct {
    Op ops[MAX_HIST];
    int count;
} History;

typedef struct {
    char id[MAX_ID];
    long long score;
} RankRow;

/* parser.c */
int tokenize(const char *line, char *scratch, char **tokens, int max_tokens);
int parse_int(const char *tok, int *out);
int valid_id(const char *tok);
void upper_copy(const char *src, char *dst, int cap);
int sb_add(char *out, int cap, int used, const char *fmt, ...);

/* store.c */
void store_init(Store *st);
int store_find(const Store *st, const char *sid);
int store_append(Store *st, const Note *note);
int store_insert(Store *st, int pos, const Note *note);
int store_remove(Store *st, int pos);
int style_index(const char *name);
const char *style_name(const Store *st);
int style_tempo(const Store *st);
unsigned int style_mask(const Store *st);

/* history.c */
void history_record(History *hist, const Op *op);
int history_undo(Store *st, History *hist, char *out, int cap);

/* mutations.c */
int mut_load(Store *st, History *hist, const char *style_tok, char *out, int cap);
int mut_add(Store *st, History *hist, const char *sid, const char *pitch_tok, const char *dur_tok,
            const char *vel_tok, char *out, int cap);
int mut_set(Store *st, History *hist, const char *sid, const char *field_tok, const char *value_tok,
            char *out, int cap);
int mut_del(Store *st, History *hist, const char *sid, char *out, int cap);
int mut_copy(Store *st, History *hist, const char *sid, const char *new_id, char *out, int cap);

/* query.c */
int query_select(const Store *st, int filtered, const char *lo_tok, const char *hi_tok, int *rows,
                 int max_rows, int *out_n);
int query_render(const Store *st, const int *rows, int n, char *out, int cap);

/* ranking.c */
int in_scale(const Store *st, int pitch);
long long note_score(const Store *st, const Note *note);
int rank_notes(const Store *st, int k, RankRow *rows, int max_rows);

/* analytics.c */
long long median_of(int *values, int n);
int stats_line(const Store *st, char *out, int cap);

/* main.c */
int dispatch(Store *st, History *hist, char **tokens, int argc, char *out, int cap);

#endif
