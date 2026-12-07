#ifndef LYRICS_COMMON_H
#define LYRICS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 24
#define MAX_TITLE 48
#define MAX_GENRE 16
#define MAX_STATUS 16
#define MAX_WORD 32
#define MAX_TOKENS 220
#define MAX_TEXT 512
#define MAX_LINE 1024
#define MAX_PAIRS 16
#define JOURNAL_LIMIT 64
#define RESULT_MAX_LINES 64
#define RESULT_LINE_LEN 1024
#define SCALE_BP 10000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char word[MAX_WORD];
    int64_t count;
} WordCount;

typedef struct {
    char id[MAX_ID];
    char title[MAX_TITLE];
    char genre[MAX_GENRE];
    int bpm;
    char status[MAX_STATUS];
    int64_t lines;
    int64_t words;
    int64_t letters;
    int64_t pos;
    int64_t neg;
    int64_t rhymes;
    char suffix[8];
    WordCount *freq;
    size_t nfreq;
    size_t freq_cap;
} Song;

typedef struct {
    Song *songs;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    char key[32];
    char value[MAX_TEXT];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    size_t count;
} PairBag;

typedef struct {
    int64_t value;
    char id[MAX_ID];
} RankRow;

typedef struct {
    int has_genre;
    char genre[MAX_GENRE];
    int has_status;
    char status[MAX_STATUS];
    int has_min_bpm;
    int64_t min_bpm;
} Filters;

typedef struct {
    Registry *repo;
    size_t depth;
    Registry *entries[JOURNAL_LIMIT];
} Journal;

typedef struct {
    Registry *repo;
    Journal *journal;
} Engine;

typedef struct {
    int count;
    char lines[RESULT_MAX_LINES][RESULT_LINE_LEN];
} Result;

typedef struct {
    int64_t lines;
    int64_t words;
    int64_t unique;
    int64_t avg_len;
    int64_t lexical;
    int64_t sentiment;
    int64_t rhyme;
    int64_t repetition;
} Metrics;

void lex_trim_copy(char *dst, size_t cap, const char *src);
void lex_lower(char *text);
void lex_upper(char *text);
bool lex_command(const char *line, char *cmd, size_t cmd_cap, char *rest, size_t rest_cap);
const char *lex_take_pair(const char *rest, char *key, size_t key_cap,
                          char *value, size_t value_cap,
                          char *remainder, size_t rem_cap);
const char *lex_split_pairs(const char *rest, PairBag *bag);
const char *lex_pair_get(const PairBag *bag, const char *key);
StatusCode lex_parse_int(const char *text, int64_t *out);
int lex_tokenize(const char *text, char (*tokens)[MAX_WORD], int max_tokens,
                 int64_t *letters);

bool dom_valid_id(const char *text);
bool dom_valid_title(const char *text);
bool dom_valid_genre(const char *text);
bool dom_valid_status(const char *text);
bool dom_valid_bpm(int64_t bpm);
bool dom_song_init(Song *song, const char *sid, const char *title,
                   const char *genre, int64_t bpm);
void dom_song_free(Song *song);
bool dom_song_copy(Song *dst, const Song *src);
bool dom_append_line(Song *song, char (*tokens)[MAX_WORD], int count,
                     int64_t letters);

Registry *reg_create(void);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Song *song);
Song *reg_find(Registry *reg, const char *sid);
bool reg_remove(Registry *reg, const char *sid);
size_t reg_count(const Registry *reg);
Registry *reg_snapshot(const Registry *reg);
void reg_restore(Registry *dst, Registry *src);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, size_t steps, Registry **out);
void jrn_free(Journal *journal);

void res_clear(Result *result);
void res_add(Result *result, const char *format, ...);

void ops_register(Engine *engine, const char *rest, Result *out);
void ops_line(Engine *engine, const char *rest, Result *out);
void ops_update(Engine *engine, const char *rest, Result *out);
void ops_remove(Engine *engine, const char *rest, Result *out);
void ops_report(Engine *engine, const char *rest, Result *out);
void ops_rollback(Engine *engine, const char *rest, Result *out);

const char *srch_build_filters(const PairBag *bag, Filters *filters);
bool srch_matches(const Song *song, const Filters *filters);
void srch_leaderboard(const Registry *repo, const PairBag *bag, Result *out);

int64_t met_ratio(int64_t numerator, int64_t denominator);
int64_t met_sentiment(const Song *song);
void met_dominant_word(const Song *song, char *out, size_t cap);
void met_theme(const Song *song, char *out, size_t cap);
Metrics met_compute(const Song *song);
int64_t met_metric_value(const Song *song, const char *metric);
void met_render_report(const Song *song, char *out, size_t cap);

#endif
