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

#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define OUTPUT_LINES 96
#define OUTPUT_LEN 128

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char ident[16];
    char hex_code[8];
    char role[16];
    int red;
    int green;
    int blue;
    int lum;
    int score;
} Color;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} LexTokens;

typedef struct {
    char lines[OUTPUT_LINES][OUTPUT_LEN];
    int count;
} Output;

typedef struct {
    Color *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char *label;
    Color *snapshot;
    size_t count;
} Frame;

typedef struct {
    Frame *frames;
    size_t count;
    size_t capacity;
    size_t limit;
} Journal;

typedef struct {
    Registry *repo;
    Journal *journal;
} OperationEngine;

const char *dom_role_name(int index);
int dom_role_bonus(const char *role);
bool dom_build(const char *ident, const char *hex_code, const char *role, Color *out);
void dom_render(const Color *color, char *buffer, size_t size);

void lex_split(const char *line, LexTokens *tokens);
bool lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_decode_id(const char *token, char *out, size_t size);
bool lex_decode_hex(const char *token, char *out, size_t size);
bool lex_decode_role(const char *token, char *out, size_t size);
bool lex_check_arity(const char *command, int count);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_has(const Registry *registry, const char *ident);
Color *reg_get(Registry *registry, const char *ident);
bool reg_add(Registry *registry, const Color *color);
bool reg_replace(Registry *registry, const Color *color);
bool reg_remove(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
Color *reg_values(const Registry *registry, size_t *count);
Color *reg_snapshot(const Registry *registry, size_t *count);
bool reg_restore(Registry *registry, const Color *snapshot, size_t count);
void reg_role_counts(const Registry *registry, int counts[5]);

bool jrn_init(Journal *journal, size_t limit);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *label, const Color *snapshot, size_t count);
size_t jrn_available(const Journal *journal);
int jrn_rewind(Journal *journal, int steps, Registry *registry);

bool ops_init(OperationEngine *engine, Registry *repo, Journal *journal);
void ops_define(OperationEngine *engine, const char **args, int argc, Output *out);
void ops_update(OperationEngine *engine, const char **args, int argc, Output *out);
void ops_remove(OperationEngine *engine, const char **args, int argc, Output *out);
void ops_rollback(OperationEngine *engine, const char **args, int argc, Output *out);

int srch_filter(const Color *colors, size_t count, const char *role, int low, int high,
                Color *out);
int srch_leaderboard(const Color *colors, size_t count, int limit, Color *out);

void met_report(const Color *colors, size_t count, Output *out);

#endif
