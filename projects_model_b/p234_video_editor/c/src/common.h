#ifndef VIDEO_EDITOR_COMMON_H
#define VIDEO_EDITOR_COMMON_H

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

#define ID_MAX 24
#define KIND_MAX 10
#define TRACK_MAX 6
#define EFFECT_MAX 12
#define TOKEN_MAX 40
#define MAX_TOKENS 12
#define MAX_ASSETS 128
#define MAX_CLIPS 512
#define MAX_HISTORY 512
#define MAX_TIME 3600000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_EXISTS,
    ST_STATE,
    ST_FULL
} StatusCode;

typedef struct {
    char id[ID_MAX];
    char kind[KIND_MAX];
    int64_t duration;
} Asset;

typedef struct {
    char id[ID_MAX];
    char asset[ID_MAX];
    char track[TRACK_MAX];
    char effect[EFFECT_MAX];
    int64_t start;
    int64_t in_ms;
    int64_t out_ms;
    int strength;
    int64_t gain;
} Clip;

typedef struct {
    Asset assets[MAX_ASSETS];
    Clip clips[MAX_CLIPS];
    int asset_count;
    int clip_count;
    int64_t next_clip;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

const char *st_code(StatusCode status);
int64_t clip_duration(const Clip *clip);

StatusCode lex_split(const char *line, char tokens[][TOKEN_MAX],
                     int max_tokens, int *count);
StatusCode lex_parse_i64(const char *text, int64_t *out);
bool lex_has(char tokens[][TOKEN_MAX], int ntok, const char *key);
StatusCode lex_get_text(char tokens[][TOKEN_MAX], int ntok, const char *key,
                        char *out, size_t cap);
StatusCode lex_int_key(char tokens[][TOKEN_MAX], int ntok, const char *key,
                       bool required, int64_t fallback, int64_t low,
                       int64_t high, int64_t *out);
StatusCode lex_validate_kv(char tokens[][TOKEN_MAX], int ntok,
                           const char *allowed[], int nallowed,
                           const char *required[], int nrequired);
StatusCode lex_require_id(const char *text, char *out, size_t cap);

StatusCode dom_default_track(const char *kind, char *out, size_t cap);
bool dom_track_ok(const char *kind, const char *track);
StatusCode dom_check_asset(const char *kind, int64_t duration);
StatusCode dom_check_trim(const Asset *asset, int64_t in_ms, int64_t out_ms,
                          int64_t start);
StatusCode dom_check_effect(const char *effect, int strength);
StatusCode dom_check_gain(int64_t gain);
StatusCode dom_make_asset(Asset *asset, const char *id, const char *kind,
                          int64_t duration);
StatusCode dom_make_clip(Clip *clip, const char *id, const Asset *asset,
                         const char *track, int64_t start, int64_t in_ms,
                         int64_t out_ms, const char *effect, int strength,
                         int64_t gain);

void reg_init(Registry *registry);
int reg_find_asset(const Registry *registry, const char *id);
int reg_find_clip(const Registry *registry, const char *id);
Asset *reg_get_asset(Registry *registry, const char *id);
Clip *reg_get_clip(Registry *registry, const char *id);
StatusCode reg_add_asset(Registry *registry, const Asset *asset);
StatusCode reg_add_clip(Registry *registry, const Asset *asset,
                        const char *track, int64_t start, int64_t in_ms,
                        int64_t out_ms, const char *effect, int strength,
                        int64_t gain, Clip **out);
StatusCode reg_remove_clip(Registry *registry, const char *id);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_can_record(const Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_restore(Journal *journal, int64_t target, Registry *out);

StatusCode ops_import(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_place(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_modify(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_remove(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_rollback(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_filter(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_report(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode ops_dispatch(Engine *engine, char tokens[][TOKEN_MAX], int ntok);
StatusCode srch_filter(const Registry *registry, char tokens[][TOKEN_MAX],
                       int ntok);
StatusCode met_report(const Registry *registry, char tokens[][TOKEN_MAX],
                      int ntok);

#endif
