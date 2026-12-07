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
#include <stdarg.h>

#define HASH_MOD 1000000007LL
#define MAX_DIM 4096LL
#define MAX_TEXT 200LL
#define MAX_SHAPES 100LL
#define TOKEN_LEN 64
#define MAX_TOKENS 10
#define REG_MAX 256
#define JRN_MAX 4096
#define MAX_TERMS 10

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_LIMIT,
    ST_STATE,
    ST_SYNTAX,
    ST_TYPE,
    ST_RANGE,
    ST_ID,
    ST_EXISTS
} StatusCode;

typedef struct {
    char id[17];
    int64_t width;
    int64_t height;
    int64_t bg;
    int64_t bright;
    int64_t contrast;
    int64_t rotation;
    char filter_name[10];
    int64_t texts;
    int64_t textlen;
    int64_t shapes;
    int64_t area;
    int64_t revision;
    int64_t checksum;
    bool active;
} Image;

typedef struct {
    Image items[REG_MAX];
    int count;
} Registry;

typedef struct {
    char id[17];
    Image snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_MAX];
    int count;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    char field[16];
    char op[3];
    char text[24];
    int64_t number;
    bool numeric;
} FilterTerm;

typedef struct {
    FilterTerm terms[MAX_TERMS];
    int term_count;
    char sort_field[8];
    bool descending;
    int64_t limit;
} QuerySpec;

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int cap);
bool lex_int(const char *token, int64_t *value);
bool lex_id(const char *token);
void lex_upper(const char *source, char *target, size_t cap);
bool lex_split_filter(const char *token, char *field, size_t field_cap,
                      char *op, size_t op_cap, char *value, size_t value_cap);
void str_append(char *buffer, size_t cap, size_t *used, const char *format, ...);

bool dom_in_range(int64_t value, int64_t low, int64_t high);
bool dom_valid_filter(const char *name);
bool dom_valid_shape(const char *kind);
int64_t dom_filter_code(const char *name);
int64_t dom_edit_code(const char *operation);
int64_t dom_checksum_seed(int64_t width, int64_t height, int64_t bg);
void dom_new_image(Image *image, const char *id, int64_t width, int64_t height,
                   int64_t bg);
void dom_clone_image(Image *target, const Image *source);
int64_t dom_ink(const Image *image);
void dom_stamp(Image *image, const char *operation, int64_t first, int64_t second);
const char *dom_state_name(const Image *image);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
const Image *reg_get_const(const Registry *registry, const char *id);
Image *reg_get(Registry *registry, const char *id);
bool reg_create(Registry *registry, const Image *image);
bool reg_replace(Registry *registry, const Image *image);
int reg_collect_all(const Registry *registry, Image *output, int cap);
int reg_collect_active(const Registry *registry, Image *output, int cap);
int reg_active_count(const Registry *registry);
int reg_filter_distinct(const Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const Image *image);
int jrn_depth(const JournalLog *journal, const char *id);
StatusCode jrn_rewind(JournalLog *journal, Registry *registry, const char *id,
                      int64_t steps);

StatusCode ops_create(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                      char *output, size_t cap);
StatusCode ops_edit(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                    char *output, size_t cap);
StatusCode ops_remove(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                      char *output, size_t cap);
StatusCode ops_undo(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                    char *output, size_t cap);
const char *ops_status_name(StatusCode status);

void met_inspect(const Image *image, char *output, size_t cap);
void met_render_row(const Image *image, char *output, size_t cap);
void met_stats(const Registry *registry, char *output, size_t cap);
int64_t met_metric_value(const Image *image, const char *field);
bool met_int_field(const Image *image, const char *field, int64_t *value);

StatusCode srch_find(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                     char *output, size_t cap);
StatusCode srch_rank(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                     char *output, size_t cap);

#endif
