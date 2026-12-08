#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_LEN 33
#define ERR_LEN 32
#define KEY_LEN 20
#define VAL_LEN 64
#define CMD_LEN 32
#define MAX_ARGS 8
#define MAX_SIDE 1000
#define MAX_AREA 1000000
#define REPLACE_MIN_BP 2500

typedef enum {
    ST_OK = 0,
    ST_ERROR,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char kind[10];
    int x;
    int y;
    int w;
    int h;
    int bg;
} JournalEntry;

typedef struct {
    char id[ID_LEN];
    int width;
    int height;
    int area;
    int base_bg;
    int bg;
    unsigned char *mask;
    JournalEntry *journal;
    int journal_count;
    int journal_cap;
} Image;

typedef struct {
    Image **items;
    int count;
    int cap;
} Registry;

typedef struct {
    char key[KEY_LEN];
    char value[VAL_LEN];
} KvArg;

typedef struct {
    char command[CMD_LEN];
    KvArg args[MAX_ARGS];
    int arg_count;
} ParsedLine;

typedef struct {
    size_t matched;
    Image **rows;
    size_t row_count;
} Board;

typedef struct {
    int count;
    int64_t total;
    int64_t mean;
    int64_t median;
} AreaStats;

extern char g_error[ERR_LEN];
void err_set(const char *code);
void err_clear(void);

Image *dom_create(const char *id, int width, int height, int bg);
void dom_free(Image *image);
int dom_erased(const Image *image);
int dom_coverage(const Image *image);
const char *dom_state(const Image *image);
bool dom_valid_rect(const Image *image, int x, int y, int w, int h);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, Image *image);
Image *reg_find(Registry *registry, const char *id);
Image *reg_at(Registry *registry, int index);
size_t reg_count(const Registry *registry);

bool jrn_record(Image *image, const char *kind, int x, int y, int w, int h, int bg);
StatusCode jrn_rewind(Image *image, int steps,
                      void (*repaint)(Image *, const JournalEntry *),
                      int *old_revision);
int jrn_geometric_count(const Image *image);
const char *jrn_last_kind(const Image *image);

StatusCode lex_parse_line(const char *line, ParsedLine *parsed);
int lex_find_arg(const ParsedLine *parsed, const char *key);
StatusCode lex_exact(const ParsedLine *parsed, const char **keys, int count,
                     const char **values);
StatusCode lex_decode_id(const char *raw, char *output);
StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *output);
StatusCode lex_decode_color(const char *raw, int *output);
void lex_color_text(int value, char *output, size_t capacity);

Image *ops_lookup(Registry *registry, const char *id);
Image *ops_create(Registry *registry, const char *id, int width, int height, int bg);
Image *ops_erase(Registry *registry, const char *id, int x, int y, int w, int h,
                 int *changed);
Image *ops_restore(Registry *registry, const char *id, int x, int y, int w, int h,
                   int *changed);
Image *ops_replace(Registry *registry, const char *id, int bg);
Image *ops_rollback(Registry *registry, const char *id, int steps, int *old_revision);

StatusCode srch_leaderboard(Registry *registry, const char *state, const char *metric,
                            int top, Board *board);
void srch_free(Board *board);

AreaStats met_area_stats(const Image *image);
void met_create_line(const Image *image, char *out, size_t cap);
void met_erase_line(const Image *image, int added, char *out, size_t cap);
void met_restore_line(const Image *image, int removed, char *out, size_t cap);
void met_replace_line(const Image *image, char *out, size_t cap);
void met_rollback_line(const Image *image, int steps, int old_revision,
                       char *out, size_t cap);
void met_inspect_line(const Image *image, char *out, size_t cap);
void met_header(size_t matched, size_t shown, char *out, size_t cap);
void met_row(int rank, const Image *image, char *out, size_t cap);

#endif
