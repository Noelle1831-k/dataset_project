#ifndef HARMONIZER_COMMON_H
#define HARMONIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_NOTES 16
#define MAX_HARMONY 80
#define MAX_ID_LEN 24
#define MAX_ARGS 16
#define MAX_KEY_LEN 31
#define MAX_VALUE_LEN 127
#define MAX_STYLE_LEN 15

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t key;
    int style_index;
    char style[MAX_STYLE_LEN + 1];
    int64_t level;
    int64_t notes[MAX_NOTES];
    int note_count;
    int64_t harmony[MAX_HARMONY];
    int harmony_count;
    int64_t total_interval;
    int64_t span;
    int64_t tension;
    int64_t score;
} Track;

typedef struct {
    char command[24];
    char keys[MAX_ARGS][MAX_KEY_LEN + 1];
    char values[MAX_ARGS][MAX_VALUE_LEN + 1];
    int arg_count;
    const char *error;
} Parsed;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t key;
    int style_index;
    int64_t level;
    int64_t notes[MAX_NOTES];
    int note_count;
} NewTrack;

typedef struct {
    bool has_key;
    int64_t key;
    bool has_style;
    int style_index;
    bool has_level;
    int64_t level;
    bool has_notes;
    int64_t notes[MAX_NOTES];
    int note_count;
} UpdateSpec;

typedef struct {
    Track *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Track *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    bool has_key;
    int64_t key;
    bool has_style;
    int style_index;
    int64_t level_min;
    int64_t level_max;
    int sort_mode;
    bool has_top;
    int64_t top;
} FilterSpec;

typedef struct {
    Track **rows;
    size_t count;
} FilterRows;

void lex_parse_line(const char *line, Parsed *parsed);
StatusCode lex_uint(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char *out);
StatusCode lex_notes(const char *text, int64_t *out, int *count);
const char *lex_check_args(const Parsed *parsed, const char *allowed[], size_t count);
bool lex_has_arg(const Parsed *parsed, const char *key);
const char *lex_get_arg(const Parsed *parsed, const char *key);

int dom_style_index(const char *token);
const char *dom_style_name(int style_index);
void dom_build(Track *track, const char *id, int64_t key, int style_index,
               int64_t level, const int64_t *notes, int note_count);
void dom_compute(Track *track);
void dom_clone(const Track *source, Track *target);

bool reg_add(Registry *registry, const Track *track);
Track *reg_get(Registry *registry, const char *id);
bool reg_exists(const Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
void reg_free(Registry *registry);
bool reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void snapshot_free(Snapshot *snapshot);
typedef struct {
    int64_t tracks;
    int64_t notes;
    int64_t harmony;
    int64_t tension;
    int64_t score;
    int64_t total_interval;
    int64_t min_note;
    int64_t max_note;
} Aggregate;
Aggregate reg_aggregate(const Registry *registry);

void jrn_init(Journal *journal, const Registry *registry);
int64_t jrn_version(const Journal *journal);
int64_t jrn_record(Journal *journal, const Registry *registry);
bool jrn_restore(Journal *journal, int64_t version, Registry *registry);
void jrn_free(Journal *journal);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
bool ops_load(Engine *engine, const NewTrack *spec, char *out, size_t cap);
bool ops_harmonize(Engine *engine, const char *id, bool has_level, int64_t level,
                   bool has_style, int style_index, char *out, size_t cap);
bool ops_update(Engine *engine, const char *id, const UpdateSpec *spec,
                char *out, size_t cap);
bool ops_remove(Engine *engine, const char *id, char *out, size_t cap);
bool ops_rollback(Engine *engine, int64_t version, char *out, size_t cap);

StatusCode srch_filter(const Registry *registry, const FilterSpec *spec,
                       FilterRows *result);
void srch_free(FilterRows *rows);

void met_track_line(const Track *track, char *out, size_t cap);
void met_report_track(const Track *track, int64_t version, char *out, size_t cap);
void met_report_global(const Registry *registry, int64_t version, char *out, size_t cap);

#endif
