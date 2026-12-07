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

#define MAX_TRACKS 256
#define MAX_CUES_PER_TRACK 64
#define MAX_TOTAL_CUES 6000
#define MAX_DURATION_MS 100000000LL
#define MIN_SIZE 4
#define MAX_SIZE 144
#define MIN_CONF 0
#define MAX_CONF 10000
#define MAX_TOKENS 14
#define MAX_LINE 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_DUP,
    ST_LIMIT,
    ST_RANGE,
    ST_STATE
} StatusCode;

typedef struct Cue {
    int64_t start_ms;
    int64_t end_ms;
    char text[52];
    int size;
    char color[12];
    int confidence;
} Cue;

typedef struct Track {
    char track_id[26];
    char lang[6];
    int64_t duration_ms;
    int order;
    Cue *cues[MAX_CUES_PER_TRACK];
    int cue_count;
} Track;

typedef struct CueRef {
    Track *track;
    Cue *cue;
} CueRef;

typedef struct ParsedLine {
    char name[64];
    int count;
    char keys[MAX_TOKENS][MAX_LINE + 1];
    char values[MAX_TOKENS][MAX_LINE + 1];
} ParsedLine;

typedef enum {
    JRN_REGISTER,
    JRN_CAPTION,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct JournalEntry {
    JournalKind kind;
    char track_id[26];
    Cue cue;
    Cue previous;
} JournalEntry;

typedef struct Journal {
    JournalEntry *entries;
    int count;
    int capacity;
} Journal;

typedef struct FilterSpec {
    bool has_track;
    char track[26];
    bool has_lang;
    char lang[6];
    bool has_color;
    char color[12];
    int min_conf;
    int max_conf;
    int64_t min_duration;
    char sort_key[8];
    char order[8];
    int limit;
} FilterSpec;

typedef struct Aggregate {
    int64_t count;
    int64_t total;
    int64_t avg;
    int64_t median;
    int p95;
    int outliers;
    int minimum;
    int maximum;
} Aggregate;

typedef struct Registry {
    Track *tracks[MAX_TRACKS];
    int count;
    int sequence;
    int64_t total_cues;
} Registry;

StatusCode lex_parse_line(const char *raw, ParsedLine *out);
bool lex_has(const ParsedLine *line, const char *key);
const char *lex_value(const ParsedLine *line, const char *key);
StatusCode lex_int(const char *value, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *value, char *out, size_t cap);
StatusCode lex_lang(const char *value, char *out, size_t cap);
StatusCode lex_text(const char *value, char *out, size_t cap);
StatusCode lex_choice(const char *value, const char *const *choices, int count);
const char *lex_status_name(StatusCode code);

int64_t dom_duration(const Cue *cue);
int dom_avg_conf(const Track *track);
int64_t dom_total_duration(const Track *track);
Cue dom_make_cue(int64_t start_ms, int64_t end_ms, const char *text, int size,
                 const char *color, int confidence);
Track *dom_make_track(const char *track_id, const char *lang, int64_t duration_ms, int order);
Cue *dom_alloc_cue(const Cue *src);
int dom_cue_index(const Track *track, int64_t start_ms);
void dom_insert_cue(Track *track, Cue *cue);

void reg_init(Registry *reg);
Track *reg_find(Registry *reg, const char *track_id);
StatusCode reg_add_track(Registry *reg, const char *track_id, const char *lang,
                         int64_t duration_ms, Track **out);
StatusCode reg_add_cue(Registry *reg, const char *track_id, const Cue *cue, Track **out);
StatusCode reg_put_cue(Track *track, const Cue *replacement);
StatusCode reg_remove_cue(Registry *reg, const char *track_id, int64_t start_ms,
                          Track **out, Cue *removed);
StatusCode reg_restore_cue(Registry *reg, const char *track_id, const Cue *cue);
StatusCode reg_remove_track(Registry *reg, const char *track_id);
int reg_all_tracks(Registry *reg, Track **out);
int reg_all_cues(Registry *reg, CueRef *out);
void reg_free(Registry *reg);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, JournalKind kind, const char *track_id,
                      const Cue *cue, const Cue *previous);
size_t jrn_size(const Journal *journal);
StatusCode jrn_rewind(Journal *journal, int steps, JournalEntry **out, int *out_count);
void jrn_free(Journal *journal);

void srch_default_spec(FilterSpec *spec);
StatusCode srch_select(Registry *reg, const FilterSpec *spec, int *matched, CueRef *rows);
int srch_rank_tracks(Registry *reg, int top, Track **out);
int64_t srch_duration_total(const CueRef *rows, int count);

Aggregate met_aggregate(const int *values, int count);
void met_cue_line(char *buffer, size_t cap, const Track *track, const Cue *cue);
void met_summary_line(char *buffer, size_t cap, int tracks, int cues,
                      int64_t total_duration, const Aggregate *agg);
void met_track_line(char *buffer, size_t cap, const Track *track, const Aggregate *agg);
void met_rank_line(char *buffer, size_t cap, int position, const Track *track);

StatusCode ops_register(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_caption(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line);
StatusCode ops_filter(Registry *reg, const ParsedLine *line);
StatusCode ops_report(Registry *reg, const ParsedLine *line);

#endif
