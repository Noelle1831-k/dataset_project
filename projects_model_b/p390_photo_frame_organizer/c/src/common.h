#ifndef PHOTO_FRAME_COMMON_H
#define PHOTO_FRAME_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 32
#define LEX_MAX_TOKEN 64
#define LEX_MAX_PAIRS 16
#define LEX_MAX_KEY 32
#define FRAME_ID_MAX 16
#define FRAME_NAME_MAX 24
#define FRAME_THEME_MAX 16
#define FRAME_TAG_MAX 8
#define FRAME_TAG_LEN 12
#define FRAME_LINE_MAX 256
#define MAX_OUT_LINES 112

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_NOT_FOUND, ST_CONFLICT, ST_EMPTY
} StatusCode;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char keys[LEX_MAX_PAIRS][LEX_MAX_KEY];
    char values[LEX_MAX_PAIRS][LEX_MAX_TOKEN];
    int count;
} PairList;

typedef struct {
    char lines[MAX_OUT_LINES][FRAME_LINE_MAX];
    int count;
} LineBuffer;

typedef struct {
    char id[FRAME_ID_MAX + 1];
    char name[FRAME_NAME_MAX + 1];
    char theme[FRAME_THEME_MAX + 1];
    int64_t width;
    int64_t height;
    int64_t rating;
    char status[8];
    int tag_count;
    char tags[FRAME_TAG_MAX][FRAME_TAG_LEN + 1];
} Frame;

typedef struct {
    Frame *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Frame *frames;
    size_t count;
    char kind[16];
} Snapshot;

typedef struct {
    Snapshot *snapshots;
    size_t count;
    size_t capacity;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationContext;

typedef struct {
    char theme[FRAME_THEME_MAX + 1];
    char status[8];
    char tag[FRAME_TAG_LEN + 1];
    int64_t min_width;
    int64_t max_width;
    int64_t min_height;
    int64_t max_height;
    int64_t min_rating;
    int64_t max_rating;
    int64_t min_area;
    int64_t max_area;
    char sort_key[8];
    bool descending;
    int64_t limit;
} FilterSpec;

typedef struct {
    int64_t position;
    Frame frame;
    int64_t value;
} RankRow;

typedef struct {
    int64_t count;
    int64_t mean_rating;
    int64_t median_rating;
    int64_t p90_rating;
    int64_t min_area;
    int64_t max_area;
    int64_t mean_area;
} Stats;

StatusCode lex_tokenize(const char *line, TokenList *tokens);
StatusCode lex_read_command(const TokenList *tokens, char *command, size_t capacity);
StatusCode lex_read_pairs(const TokenList *tokens, PairList *pairs);
const char *lex_pair_get(const PairList *pairs, const char *key);
bool lex_pair_has(const PairList *pairs, const char *key);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_token(const char *text, size_t maximum, char *out, size_t capacity);
const char *lex_status_text(StatusCode status);

bool dom_id_valid(const char *text);
bool dom_status_valid(const char *text);
StatusCode dom_build_frame(const PairList *pairs, Frame *frame);
StatusCode dom_apply_update(const Frame *frame, const PairList *pairs, Frame *changed);
int64_t dom_area(const Frame *frame);
bool dom_record(const Frame *frame, char *out, size_t capacity);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_contains(const Registry *registry, const char *id);
Frame *reg_find(Registry *registry, const char *id);
bool reg_put(Registry *registry, const Frame *frame);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);
Frame *reg_ordered(const Registry *registry, size_t *count);
void reg_aggregate(const Registry *registry, int64_t *active, int64_t *retired);
Frame *reg_snapshot(const Registry *registry, size_t *count);
bool reg_restore(Registry *registry, const Frame *frames, size_t count);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
int64_t jrn_version(const JournalLog *journal);
bool jrn_record(JournalLog *journal, Registry *registry, const char *kind,
                int64_t *version);
const Snapshot *jrn_read(const JournalLog *journal, int64_t version);
bool jrn_rollback(JournalLog *journal, Registry *registry, int64_t target,
                  int64_t *version);

StatusCode srch_parse_filter(const PairList *pairs, FilterSpec *spec);
bool srch_matches(const Frame *frame, const FilterSpec *spec);
size_t srch_filter(const Frame *frames, size_t count, const FilterSpec *spec,
                   Frame *output, size_t capacity);
StatusCode srch_decode_version(const char *text, int64_t *version);
StatusCode srch_parse_leaderboard(const PairList *pairs, char *metric, size_t capacity,
                                  int64_t *top);
size_t srch_rank(const Frame *frames, size_t count, const char *metric, int64_t top,
                 RankRow *rows, size_t capacity);

int64_t met_mean(const int64_t *values, size_t count);
int64_t met_lower_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int percent);
Stats met_evaluate(const Frame *frames, size_t count);
bool met_format_stats(const Frame *frames, size_t count, char *out, size_t capacity);
bool met_add_line(LineBuffer *buffer, const char *line);
void met_clear(LineBuffer *buffer);

int64_t ops_leaderboard_top_max(void);

StatusCode ops_register(OperationContext *context, const PairList *pairs,
                       LineBuffer *output);
StatusCode ops_update(OperationContext *context, const PairList *pairs,
                     LineBuffer *output);
StatusCode ops_remove(OperationContext *context, const PairList *pairs,
                     LineBuffer *output);
StatusCode ops_inspect(OperationContext *context, const PairList *pairs,
                      LineBuffer *output);
StatusCode ops_filter(OperationContext *context, const PairList *pairs,
                     LineBuffer *output);
StatusCode ops_leaderboard(OperationContext *context, const PairList *pairs,
                          LineBuffer *output);
StatusCode ops_rollback(OperationContext *context, const PairList *pairs,
                       LineBuffer *output);

#endif
