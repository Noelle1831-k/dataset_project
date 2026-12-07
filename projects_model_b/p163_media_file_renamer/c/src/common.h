#ifndef MEDIA_COMMON_H
#define MEDIA_COMMON_H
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

#define MAX_RECORDS 512
#define MAX_TRANSACTIONS 700
#define MAX_SNAPSHOTS 220
#define MAX_REPLY_LINES 1100
#define MAX_LINE 192
#define MAX_TOKEN 256
#define MAX_FIELDS 16
#define MAX_KEY 32
#define MAX_VALUE 256
#define MAX_ID 16
#define MAX_NAME 60
#define MAX_FOLDER 30
#define MAX_STEM 55
#define MAX_EXT 5
#define MAX_GROUPS 512

typedef enum {
    ST_OK = 0,
    ST_CMD,
    ST_SYNTAX,
    ST_ARG,
    ST_NUM,
    ST_VALUE,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char name[MAX_NAME + 1];
    char kind[8];
    int64_t size;
    char folder[MAX_FOLDER + 1];
} MediaFile;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char lines[MAX_REPLY_LINES][MAX_LINE];
    int count;
    StatusCode status;
} Reply;

typedef struct {
    char stem[MAX_STEM + 1];
    char ext[MAX_EXT + 1];
    bool ok;
} NameParts;

typedef struct {
    MediaFile record;
    StatusCode status;
} BuildResult;

typedef struct {
    char text[MAX_VALUE];
    int64_t number;
    StatusCode status;
} FieldValue;

typedef struct {
    MediaFile items[MAX_RECORDS];
    int count;
} Registry;

typedef struct {
    char id[MAX_ID + 1];
    bool existed;
    MediaFile before;
} Snapshot;

typedef struct {
    Snapshot items[MAX_SNAPSHOTS];
    int count;
} Transaction;

typedef struct {
    Transaction items[MAX_TRANSACTIONS];
    int count;
} Journal;

typedef struct {
    char text[MAX_FOLDER + 1];
} GroupKey;

typedef struct {
    int count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t min;
    int64_t max;
    int64_t p90;
} Stats;

const char *lex_status_text(StatusCode status);
void lex_split(const char *line, char tokens[][MAX_TOKEN], int capacity, int *count);
StatusCode lex_parse_fields(const char tokens[][MAX_TOKEN], int count, Fields *fields);
const char *fields_get(const Fields *fields, const char *key);
bool fields_has(const Fields *fields, const char *key);
StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_enum(const char *raw, const char *const *allowed, int count,
                          char *out, size_t capacity);
bool lex_chars_ok(const char *raw, const char *allowed);
StatusCode lex_parse_id(const char *raw, char *out, size_t capacity);
StatusCode lex_parse_folder(const char *raw, char *out, size_t capacity);
StatusCode lex_parse_size(const char *raw, int64_t *out);

MediaFile dom_clone(const MediaFile *source);
void dom_clone_into(MediaFile *target, const MediaFile *source);
NameParts dom_split_name(const char *name);
bool dom_valid_name(const char *name);
StatusCode dom_build_record(MediaFile *record, const char *id, const char *name,
                            const char *kind, int64_t size, const char *folder);
FieldValue dom_decode_field(const char *field, const char *raw);
void dom_assign_field(MediaFile *record, const char *field, const FieldValue *value);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const MediaFile *record);
MediaFile *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id, MediaFile *out);
void reg_restore(Registry *registry, const MediaFile *record);
void reg_erase(Registry *registry, const char *id);
int reg_count(const Registry *registry);
bool reg_name_used(const Registry *registry, const char *name, const char *exclude);
int reg_records_sorted(const Registry *registry, MediaFile *out);
int reg_copy_all(const Registry *registry, MediaFile *out);

Journal *jrn_create(void);
void jrn_destroy(Journal *journal);
int jrn_record(Journal *journal, const Snapshot *snapshots, int count);
int jrn_count(const Journal *journal);
int jrn_rollback(Journal *journal, int steps, Registry *registry);

StatusCode ops_shape(const Fields *fields, const char *const *required, int required_count,
                     const char *const *optional, int optional_count);
bool ops_valid_component(const char *text, size_t limit);
bool ops_valid_template(const char *text);
bool ops_render_template(const char *text, const MediaFile *record, int index,
                         char *out, size_t capacity);
void ops_register(Registry *registry, Journal *journal, const Fields *fields, Reply *reply);
void ops_update(Registry *registry, Journal *journal, const Fields *fields, Reply *reply);
void ops_remove(Registry *registry, Journal *journal, const Fields *fields, Reply *reply);
void ops_rename(Registry *registry, Journal *journal, const Fields *fields, Reply *reply);
void ops_rollback(Registry *registry, Journal *journal, const Fields *fields, Reply *reply);

int srch_compare(const MediaFile *left, const MediaFile *right,
                 const char *sort_key, const char *order);
void srch_scan(const MediaFile *records, int count, const char *kind,
               int64_t min_size, int64_t max_size, const char *folder,
               const char *sort_key, const char *order, int limit,
               MediaFile *rows, int *shown, int *total);
void srch_render(Reply *reply, const MediaFile *rows, int shown, int total);

void reply_reset(Reply *reply);
void reply_push(Reply *reply, const char *format, ...);
void met_summarize(const int64_t *values, int count, Stats *stats);
int met_group_keys(const MediaFile *records, int count, const char *by, GroupKey *keys);
int met_collect_values(const MediaFile *records, int count, const char *by,
                       const char *key, int64_t *values);
void met_format_group(Reply *reply, const char *key, const Stats *stats);

#endif
