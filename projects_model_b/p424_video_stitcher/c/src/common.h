#ifndef MODEL_B_COMMON_H
#define MODEL_B_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define LEX_TOKEN_CAP 128
#define LEX_MAX_TOKENS 16
#define LEX_ID_CAP 17
#define LEX_ARGS_CAP 16
#define MAX_CLIPS 256
#define MAX_PROJECTS 128
#define MAX_CLIP_IDS 8
#define MAX_JOURNAL 256
#define OUT_CAP 16384

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef struct { char key[24]; char value[LEX_TOKEN_CAP]; } Arg;
typedef struct { Arg items[LEX_ARGS_CAP]; int count; } Args;
typedef struct {
    char id[LEX_ID_CAP];
    int64_t duration;
    int fps, width, height, bitrate, quality;
} Clip;
typedef struct {
    char id[LEX_ID_CAP];
    char clip_ids[MAX_CLIP_IDS][LEX_ID_CAP];
    int clip_count;
    char mode[6];
    int64_t requested, total;
    int smooth, clamped;
    char alerts[64];
} Project;
typedef struct {
    Clip clips[MAX_CLIPS];
    int clip_count;
    Project projects[MAX_PROJECTS];
    int project_count;
} Registry;
typedef struct { Registry snapshots[MAX_JOURNAL]; int count; } Journal;
typedef struct { int count; int64_t mean, median, p90; int outliers; } Stats;

StatusCode lex_tokens(const char *line, char tokens[][LEX_TOKEN_CAP], int capacity, int *count);
bool lex_parse_args(char tokens[][LEX_TOKEN_CAP], int count, Args *args);
int lex_arg_index(const Args *args, const char *key);
bool lex_has(const Args *args, const char *key);
const char *lex_get(const Args *args, const char *key, const char *fallback);
bool lex_only(const Args *args, const char *const *allowed, int allowed_count);
bool lex_is_int(const char *text);
bool lex_to_i64(const char *text, int64_t *out);
bool lex_bounded(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_is_id(const char *text);
StatusCode lex_csv(const char *text, char ids[][LEX_ID_CAP], int *count);

bool dom_valid_field(const char *name, int64_t value);
StatusCode dom_assemble(const char *pid, char ids[][LEX_ID_CAP], int count,
                        const char *mode, int64_t requested, Registry *reg, Project *out);

void reg_init(Registry *reg);
Clip *reg_find_clip(Registry *reg, const char *id);
Project *reg_find_project(Registry *reg, const char *id);
StatusCode reg_add_clip(Registry *reg, const Clip *clip);
StatusCode reg_add_project(Registry *reg, const Project *project);
int reg_projects_using(const Registry *reg, const char *cid, char ids[][LEX_ID_CAP]);
void reg_remove_clip(Registry *reg, const char *cid);
int reg_rebuild(Registry *reg, char ids[][LEX_ID_CAP], int count);

void ops_register(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap);
void ops_update(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap);
void ops_remove(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap);
void ops_stitch(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap);
void ops_inspect(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap);

void jrn_init(Journal *jrn);
int jrn_depth(const Journal *jrn);
bool jrn_can_rollback(const Journal *jrn, int steps);
const Registry *jrn_peek(const Journal *jrn, int steps);
void jrn_capture(Journal *jrn, const Registry *reg);
StatusCode jrn_rollback(Journal *jrn, Registry *reg, int steps, char out[], size_t cap);

void srch_query(const Registry *reg, const Args *args, char out[], size_t cap);

void met_render_clip(const Clip *clip, char out[], size_t cap);
void met_render_project(const Project *project, char out[], size_t cap);
void met_render_rank(int rank, const char *pid, int64_t value, char out[], size_t cap);
void met_summarize(const int64_t *values, int count, Stats *stats);
void met_render_stats(const char *scope, const char *metric, const Stats *stats,
                      char out[], size_t cap);
#endif
