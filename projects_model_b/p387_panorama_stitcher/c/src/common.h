#ifndef P387_COMMON_H
#define P387_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define P387_MAX_FRAMES 64
#define P387_MAX_PROJECTS 64
#define P387_MAX_PLAN_FRAMES 8
#define P387_MAX_ARGS 24
#define P387_MAX_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_RANGE,
    ST_LIMIT,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_NO_HISTORY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[17];
    int64_t width;
    int64_t height;
    int64_t exposure;
    int64_t rotation;
    int64_t overlap;
    int64_t tint;
} Frame;

typedef struct {
    char id[17];
    char mode[8];
    char band[8];
    char grade[10];
    int64_t width;
    int64_t height;
    int64_t pixels;
    int64_t quality;
    int frame_count;
    char frame_ids[P387_MAX_PLAN_FRAMES][17];
} Project;

typedef struct {
    Frame frames[P387_MAX_FRAMES];
    int frame_count;
    Project projects[P387_MAX_PROJECTS];
    int project_count;
} Registry;

typedef struct {
    char key[17];
    char *value;
} Arg;

typedef struct {
    Arg items[P387_MAX_ARGS];
    int count;
} Args;

typedef struct {
    StatusCode error;
    char command[17];
    Args args;
} Parsed;

typedef struct {
    Frame *frames;
    int frame_count;
    Project *projects;
    int project_count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
    int64_t replays;
    Registry *registry;
} Journal;

const char *lex_status(StatusCode status);
char *lex_lower(char *text);
bool lex_valid_key(const char *text);
bool lex_valid_tag(const char *text);
StatusCode lex_parse_int(const char *text, int64_t *value);
StatusCode lex_parse_line(char *line, Parsed *parsed);
const Arg *lex_find_arg(const Args *args, const char *key);
StatusCode lex_read_int(const Args *args, const char *key, bool required, int64_t fallback,
                        int64_t *value);
StatusCode lex_split_ids(const char *text, char ids[][17], int capacity, int *count);

bool dom_in_range(int64_t value, int64_t low, int64_t high);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_floor_div(int64_t value, int64_t divisor);
const char *dom_grade(int64_t quality);
int64_t dom_mode_factor(const char *mode);
const char *dom_mode_band(const char *mode);
bool dom_valid_mode(const char *mode);

void reg_init(Registry *registry);
int reg_frame_count(const Registry *registry);
int reg_project_count(const Registry *registry);
Frame *reg_find_frame(Registry *registry, const char *id);
Project *reg_find_project(Registry *registry, const char *id);
StatusCode reg_add_frame(Registry *registry, const Frame *frame);
StatusCode reg_remove_frame(Registry *registry, const char *id);
StatusCode reg_add_project(Registry *registry, const Project *project);
void reg_restore(Registry *registry, const Snapshot *snapshot);

StatusCode jrn_init(Journal *journal, Registry *registry);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_record(Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps);
void jrn_describe(const Journal *journal, int64_t steps, char *out, size_t capacity);

StatusCode ops_dispatch(const char *command, const Args *args, Registry *registry,
                        char *out, size_t capacity);

bool srch_is_field(const char *name);
int64_t srch_field_value(const Frame *frame, const char *name);
int srch_filter(const Frame *frames, int count, const char *field, int64_t low, int64_t high,
                const char *sort_field, bool descending, int64_t limit, Frame *out);
int srch_ranking(const Project *projects, int count, Project *out);
int srch_rank_of(const Project *projects, int count, const char *id);
const Project *srch_best(const Project *projects, int count);

StatusCode met_report(const Args *args, const Registry *registry, char *out, size_t capacity);

#endif
