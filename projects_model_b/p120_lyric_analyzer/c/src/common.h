#ifndef P120_COMMON_H
#define P120_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FIELDS 16
#define MAX_KEY_LEN 23
#define MAX_FIELD_VALUE 511
#define MAX_SONGS 256
#define MAX_JOURNAL 64
#define MAX_LINES 20
#define MAX_WORDS 12
#define MAX_WORD_LEN 16
#define MAX_LYRIC_CHARS 420
#define MAX_ID_LEN 20
#define MAX_TEXT_LEN 32
#define LINE_BUFFER 1024

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUPLICATE,
    ST_LIMIT, ST_UNKNOWN, ST_SYNTAX
} StatusCode;

typedef struct {
    char key[MAX_KEY_LEN + 1];
    char value[MAX_FIELD_VALUE + 1];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char sid[MAX_ID_LEN + 1];
    char title[MAX_TEXT_LEN + 1];
    char artist[MAX_TEXT_LEN + 1];
    char genre[8];
    char theme[8];
    int bpm;
    int line_count;
    int word_total;
    int word_count[MAX_LINES];
    char words[MAX_LINES][MAX_WORDS][MAX_WORD_LEN + 1];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int count;
    int capacity;
} Registry;

typedef struct {
    bool has_before;
    Song before;
    char sid[MAX_ID_LEN + 1];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
    int limit;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Operations;

typedef struct {
    int64_t lines;
    int64_t words;
    int64_t unique;
    int64_t avg_len;
    int64_t tone;
    int64_t rhyme;
    int64_t repeat;
    int64_t score;
} Stats;

StatusCode lex_parse_line(const char *line, char *verb, FieldMap *map, bool *present);
const char *lex_status_code(StatusCode status);
StatusCode lex_text_arg(const FieldMap *map, const char *name, bool required,
                        size_t limit, char *out, size_t cap);
StatusCode lex_int_arg(const FieldMap *map, const char *name, int64_t low, int64_t high,
                       bool required, int64_t fallback, int64_t *out);
StatusCode lex_allowed_arg(const FieldMap *map, const char *name, const char *const *allowed,
                           int count, bool required, char *out, size_t cap);
StatusCode lex_reject_unknown(const FieldMap *map, const char *const *allowed, int count);

extern const char *const GENRES[];
extern const int GENRE_COUNT;
extern const char *const THEMES[];
extern const int THEME_COUNT;

StatusCode dom_build(const FieldMap *map, Song *song, const Song *base);
void dom_clone(Song *dst, const Song *src);
int64_t dom_word_chars(const Song *song);

void reg_init(Registry *registry);
const Song *reg_get(const Registry *registry, const char *sid);
bool reg_has(const Registry *registry, const char *sid);
void reg_put(Registry *registry, const Song *song);
bool reg_remove(Registry *registry, const char *sid);
int reg_count(const Registry *registry);
bool reg_full(const Registry *registry);
int reg_ordered(const Registry *registry, const Song **out, int cap);
int reg_genre_count(const Registry *registry, const char *genre);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Song *before, const char *sid);
int jrn_size(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *restored, int *remaining);

StatusCode ops_register(Operations *ops, const FieldMap *map, char *out, size_t cap);
StatusCode ops_update(Operations *ops, const FieldMap *map, char *out, size_t cap);
StatusCode ops_remove(Operations *ops, const FieldMap *map, char *out, size_t cap);
StatusCode ops_rollback(Operations *ops, const FieldMap *map, char *out, size_t cap);

StatusCode met_calculate(const Song *song, Stats *stats);
int64_t met_metric_value(const Stats *stats, const char *name);
StatusCode met_render_song(const Song *song, char *out, size_t cap);
StatusCode met_render_stats(const Song *song, const Stats *stats, char *out, size_t cap);

StatusCode srch_filter(const Registry *registry, const FieldMap *map, FILE *out);
StatusCode srch_leaderboard(const Registry *registry, const FieldMap *map, FILE *out);

#endif
