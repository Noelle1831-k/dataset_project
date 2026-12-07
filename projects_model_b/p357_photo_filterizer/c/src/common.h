#ifndef PHOTO_FILTERIZER_COMMON_H
#define PHOTO_FILTERIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PHOTOS 4096
#define MAX_HISTORY 32768
#define MAX_FIELDS 16
#define ID_CAP 24
#define FILTER_CAP 16
#define LINE_CAP 2048

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    StatusCode status;
    char text[16];
} Status;

typedef struct {
    char key[16];
    char value[48];
} Field;

typedef struct {
    char command[24];
    Field fields[MAX_FIELDS];
    int field_count;
} ParsedLine;

typedef struct {
    char photo_id[ID_CAP];
    int64_t pixels;
    char filter_name[FILTER_CAP];
    int64_t intensity;
    int64_t revisions;
} Photo;

typedef struct {
    char filter_name[FILTER_CAP];
    int64_t intensity;
    int64_t revisions;
} Snapshot;

typedef struct {
    Photo photos[MAX_PHOTOS];
    int count;
    int64_t edits;
    int64_t rollbacks;
} Registry;

typedef struct {
    char photo_id[ID_CAP];
    Snapshot snapshot;
    bool active;
} HistoryRecord;

typedef struct {
    HistoryRecord records[MAX_HISTORY];
    int count;
    int64_t pushes;
    int64_t pops;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

void st_set(Status *status, StatusCode code, const char *text);
bool st_ok(const Status *status);
bool lex_is_blank(const char *line);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out, Status *status);
bool lex_decode_id(const char *text, Status *status);
bool lex_decode_word(const char *text, Status *status);
bool lex_parse_line(const char *line, ParsedLine *out, Status *status);
const char *lex_field(const ParsedLine *line, const char *key);
bool lex_require_keys(const ParsedLine *line, const char **required, int required_count,
                      const char **optional, int optional_count, Status *status);

bool dom_build_photo(Photo *photo, const char *photo_id, int64_t pixels, Status *status);
int64_t dom_score(const Photo *photo);
Snapshot dom_snapshot(const Photo *photo);
void dom_restore(Photo *photo, const Snapshot *snapshot);
bool dom_decode_filter(const char *name, Status *status);
bool dom_validate_apply(const Photo *photo, const char *filter_name, int64_t intensity, Status *status);
bool dom_validate_update(const Photo *photo, int64_t intensity, Status *status);
bool dom_apply_edit(Photo *photo, const char *filter_name, int64_t intensity);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Photo *photo, Status *status);
Photo *reg_find(Registry *registry, const char *photo_id);
Photo *reg_require(Registry *registry, const char *photo_id, Status *status);
int64_t reg_total_pixels(const Registry *registry);
int64_t reg_count_filter(const Registry *registry, const char *filter_name);
int64_t reg_size(const Registry *registry);
void reg_mark_edit(Registry *registry);
void reg_mark_rollback(Registry *registry);

void jrn_init(Journal *journal);
bool jrn_push(Journal *journal, const char *photo_id, const Snapshot *snapshot, Status *status);
bool jrn_pop(Journal *journal, const char *photo_id, Snapshot *out);
int64_t jrn_depth(const Journal *journal, const char *photo_id);
int64_t jrn_total_depth(const Journal *journal);
bool jrn_has_history(const Journal *journal, const char *photo_id);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
bool ops_load(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status);
bool ops_apply(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status);
bool ops_update(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status);
bool ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status);
bool ops_inspect(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status);

bool srch_passes(const Photo *photo, const char *filter_name, int64_t minimum, int64_t maximum);
int srch_select(const Registry *registry, const char *filter_name, int64_t minimum, int64_t maximum,
                Photo *out, int cap);
void srch_order(Photo *photos, int count, const char *order);
int srch_leaderboard(const Registry *registry, int64_t top, Photo *out, int cap);
int srch_truncate(Photo *photos, int count, int64_t top);

int64_t met_mean_bp(const int64_t *values, int count);
int64_t met_percentile(int64_t *values, int count, int rank);
int64_t met_median(int64_t *values, int count);
const char *met_top_filter(const Registry *registry);
bool met_format_photo(const Photo *photo, char *out, size_t cap);
bool met_render_report(const Registry *registry, const Journal *journal, char *out, size_t cap);

#endif
