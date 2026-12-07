#ifndef TEXTURE_COMMON_H
#define TEXTURE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 8
#define MAX_TEXTURES 128
#define MAX_HISTORY 128
#define MAX_TOKENS 10
#define TOKEN_MAX 40
#define MAX_SIDE 64
#define MAX_GRID (MAX_SIDE * MAX_SIDE)

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS,
    ST_RANGE, ST_MODE, ST_STATE, ST_SYNTAX, ST_UNKNOWN, ST_LIMIT, ST_INTERNAL
} StatusCode;

typedef enum {
    CMD_CREATE, CMD_BRUSH, CMD_NOISE, CMD_BLEND,
    CMD_ROLLBACK, CMD_REPORT, CMD_LEADERBOARD, CMD_EXIT, CMD_QUIT
} CommandId;

typedef struct {
    int count;
    char item[MAX_TOKENS][TOKEN_MAX];
} TokenList;

typedef struct {
    char ident[MAX_ID + 1];
    int width;
    int height;
    int64_t seed;
    int *grid;
    int revision;
} Texture;

typedef struct {
    char ident[MAX_ID + 1];
} JournalEvent;

typedef struct {
    int *cells;
} Snapshot;

typedef struct {
    char ident[MAX_ID + 1];
    Snapshot stack[MAX_HISTORY];
    int depth;
} JournalSlot;

typedef struct {
    JournalSlot slots[MAX_TEXTURES];
    int slot_count;
    JournalEvent events[MAX_HISTORY * 2];
    int event_count;
} JournalLog;

typedef struct {
    Texture items[MAX_TEXTURES];
    int count;
    int created;
} Registry;

typedef struct {
    int64_t value;
    char ident[MAX_ID + 1];
} LeaderRow;

typedef struct {
    int count;
    int64_t total;
    int minimum;
    int maximum;
    int64_t mean_bp;
    int median;
    int p90;
    int64_t edge;
    int64_t checksum;
    int bands[4];
} ReportData;

const char *lex_status_name(StatusCode status);
StatusCode lex_parse_line(const char *line, CommandId *cmd, TokenList *tokens);
StatusCode lex_decode_id(const char *text, char out[MAX_ID + 1]);
StatusCode lex_to_int(const char *text, int64_t low, int64_t high, int64_t *value);
void lex_upper(char *text);

int64_t dom_hash32(int x, int y, int64_t seed, int salt);
int dom_clamp8(int64_t value);
StatusCode dom_create(Texture *texture, const char *ident, int width, int height, int64_t seed);
int64_t dom_checksum(const Texture *texture);
int64_t dom_edge_error(const Texture *texture);
void dom_free(Texture *texture);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, Texture *texture);
StatusCode reg_get(Registry *registry, const char *ident, Texture **out);
int reg_all(Registry *registry, Texture **out, int capacity);
int reg_count(const Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const Texture *texture, const char *action);
int jrn_depth(const JournalLog *journal, const char *ident);
StatusCode jrn_restore(JournalLog *journal, Texture *texture, int steps);
int jrn_trace_size(const JournalLog *journal);

StatusCode ops_create(Registry *registry, const TokenList *args, char *line, size_t cap);
StatusCode ops_brush(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap);
StatusCode ops_noise(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap);
StatusCode ops_blend(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap);
StatusCode ops_rollback(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap);

bool srch_parse_metric(const char *text, char out[10]);
int64_t srch_metric(const Texture *texture, const char *metric);
void srch_histogram(const Texture *texture, int bands[4]);
int srch_leaderboard(Registry *registry, const char *metric, int limit, LeaderRow *rows, int capacity);

void met_report(const Texture *texture, int history_depth);
void met_leaderboard(Registry *registry, const char *metric, int limit);
#endif
