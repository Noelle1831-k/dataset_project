#ifndef P199_COMMON_H
#define P199_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_LINE 1024
#define MAX_WORD 128
#define MAX_PAIRS 16
#define MAX_TRACKS 2048
#define MAX_JOURNAL 4096
#define MAX_ID 32
#define MAX_GENRE 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_DUP_ID
} StatusCode;

typedef struct {
    char key[MAX_ID];
    char value[MAX_WORD];
} Pair;

typedef struct {
    char command[MAX_ID];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} ParsedLine;

typedef struct {
    char id[MAX_ID];
    char genre[MAX_GENRE];
    int64_t confidence;
    int64_t energy;
    int64_t tempo;
} Track;

typedef enum {
    JOP_REGISTER = 0,
    JOP_UPDATE,
    JOP_REMOVE
} JournalOp;

typedef struct {
    JournalOp op;
    char id[MAX_ID];
    bool has_prior;
    Track prior;
} Undo;

typedef struct {
    Undo entries[MAX_JOURNAL];
    int depth;
    int64_t applied;
} JournalLog;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
    int64_t operations;
} Registry;

typedef struct {
    bool has_genre;
    char genre[MAX_GENRE];
    bool has_min_confidence;
    int64_t min_confidence;
    bool has_max_confidence;
    int64_t max_confidence;
    bool has_min_energy;
    int64_t min_energy;
    bool has_max_energy;
    int64_t max_energy;
    bool has_max_tempo;
    int64_t max_tempo;
    char sort_field[MAX_GENRE];
    char direction[MAX_GENRE];
    bool has_limit;
    int64_t limit;
} FilterSpec;

typedef struct {
    int64_t count;
    int64_t mean_confidence;
    int64_t median_confidence;
    int64_t p90_confidence;
    int64_t high;
} Summary;

typedef struct {
    Track items[MAX_TRACKS];
    int count;
} TrackList;

StatusCode lex_parse_line(const char *line, ParsedLine *out);
bool lex_parse_i64(const char *text, int64_t *value);
bool lex_valid_id(const char *text);
bool lex_valid_key(const char *text);
const char *lex_find_value(const ParsedLine *line, const char *key);
bool lex_exact_keys(const ParsedLine *line, const char *const *keys, int key_count);
bool lex_subset_keys(const ParsedLine *line, const char *const *keys, int key_count);

bool dom_genre_valid(const char *genre);
bool dom_ranges_valid(int64_t confidence, int64_t energy, int64_t tempo);
void dom_make_track(Track *track, const char *id, const char *genre,
                    int64_t confidence, int64_t energy, int64_t tempo);
void dom_apply_updates(const Track *track, const int64_t *confidence,
                       const int64_t *energy, const int64_t *tempo, Track *out);
const char *dom_tier(int64_t confidence);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Track *track);
bool reg_get(const Registry *registry, const char *id, Track *out);
bool reg_remove(Registry *registry, const char *id, Track *out);
bool reg_replace(Registry *registry, const Track *track);
void reg_put_back(Registry *registry, const Track *track);
const Track *reg_at(const Registry *registry, int index);
int reg_count(const Registry *registry);

void jrn_init(JournalLog *journal);
bool jrn_record(JournalLog *journal, JournalOp op, const char *id, const Track *prior);
bool jrn_pop(JournalLog *journal, Undo *out);
int jrn_depth(const JournalLog *journal);

StatusCode ops_register(Registry *registry, JournalLog *journal, const char *id,
                        const char *genre, int64_t confidence, int64_t energy,
                        int64_t tempo, char *line, size_t line_size);
StatusCode ops_update(Registry *registry, JournalLog *journal, const char *id,
                      const int64_t *confidence, const int64_t *energy,
                      const int64_t *tempo, char *line, size_t line_size);
StatusCode ops_remove(Registry *registry, JournalLog *journal, const char *id,
                      char *line, size_t line_size);
StatusCode ops_rollback(Registry *registry, JournalLog *journal, char *line, size_t line_size);

void srch_spec_init(FilterSpec *spec);
int srch_filter(const Registry *registry, const FilterSpec *spec, Track *out, int capacity);
void srch_rank(const Registry *registry, const char *metric, const char *genre,
               bool has_genre, int64_t limit, TrackList *eligible, TrackList *top);

int64_t met_mean(const int64_t *values, int count);
int64_t met_lower_median(const int64_t *values, int count);
int64_t met_percentile_90(const int64_t *values, int count);
void met_summarize_tracks(const Track *tracks, int count, Summary *summary);
void met_summarize_registry(const Registry *registry, Summary *summary);
void met_render_summary(const Summary *summary, char *out, size_t out_size);
void met_render_track(const Track *track, char *out, size_t out_size);
const char *met_status_error(StatusCode status);

#endif
