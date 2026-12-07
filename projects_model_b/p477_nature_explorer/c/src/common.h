#ifndef NATURE_COMMON_H
#define NATURE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_TEXT 16
#define MAX_SPECIES 1024
#define MAX_OBS 2048
#define MAX_JOURNAL 2048
#define MAX_LEADERBOARD 50
#define MAX_TOKENS 12
#define MAX_KV 8
#define TOKEN_TEXT 64
#define VALUE_TEXT 32
#define HABITAT_TEXT 12
#define KIND_TEXT 8
#define WEATHER_TEXT 8

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_RANGE,
    ST_LIMIT,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char items[MAX_TOKENS][TOKEN_TEXT];
    int count;
} TokenList;

typedef struct {
    char key[24];
    char value[VALUE_TEXT];
} KvPair;

typedef struct {
    KvPair items[MAX_KV];
    int count;
} KvMap;

typedef struct {
    bool used;
    char sid[ID_TEXT + 1];
    char name[ID_TEXT + 1];
    char kind[KIND_TEXT];
    char habitat[HABITAT_TEXT];
    int64_t rarity;
} Species;

typedef struct {
    bool used;
    int species_index;
    char oid[ID_TEXT + 1];
    char sid[ID_TEXT + 1];
    int64_t count;
    int64_t conf;
    int64_t points;
    char weather[WEATHER_TEXT];
} Observation;

typedef struct {
    int *slots;
    int count;
    int capacity;
} Bucket;

typedef struct {
    Species species[MAX_SPECIES];
    int species_slots;
    int species_used;
    Observation observations[MAX_OBS];
    int observation_slots;
    int observation_used;
    Bucket buckets[MAX_SPECIES];
} Registry;

typedef enum {
    JRN_SPECIES_ADD = 0,
    JRN_OBS_ADD,
    JRN_OBS_UPDATE,
    JRN_OBS_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    char id[ID_TEXT + 1];
    Observation saved;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    bool has_habitat;
    char habitat[HABITAT_TEXT];
    bool has_kind;
    char kind[KIND_TEXT];
    bool has_min;
    int64_t min_conf;
    bool has_max;
    int64_t max_conf;
} Filters;

typedef struct {
    char sid[ID_TEXT + 1];
    char name[ID_TEXT + 1];
    int64_t rarity;
    int64_t points;
    int64_t observations;
} RankRow;

typedef struct {
    int64_t species;
    int64_t observations;
    int64_t units;
    int64_t points;
    int64_t mean_conf_bp;
    int64_t median_conf;
    int64_t p90_conf;
    int64_t rare_obs;
    char top_habitat[HABITAT_TEXT];
} Summary;

typedef struct {
    StatusCode status;
    char id[ID_TEXT + 1];
    int64_t value;
    int64_t undone;
    int64_t depth;
} OpResult;

int lex_split(const char *line, TokenList *out);
bool lex_is_id(const char *text);
StatusCode lex_parse_kv(const TokenList *tokens, int start, KvMap *out);
const char *lex_get(const KvMap *kv, const char *key);
StatusCode lex_to_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_exact_keys(const KvMap *kv, const char *const *keys, int key_count);
StatusCode lex_only_keys(const KvMap *kv, const char *const *keys, int key_count);
void lex_copy(char *dst, size_t capacity, const char *src);

bool dom_valid_kind(const char *value);
bool dom_valid_habitat(const char *value);
bool dom_valid_weather(const char *value);
int64_t dom_score(int64_t rarity, int64_t count, int64_t conf);
StatusCode dom_build_species(const KvMap *kv, Species *out);
StatusCode dom_build_observation(const KvMap *kv, const Species *species,
                                 Observation *out);

void reg_init(Registry *reg);
int reg_species_used(const Registry *reg);
int reg_species_index(const Registry *reg, const char *sid);
const Species *reg_species_at(const Registry *reg, int index);
StatusCode reg_add_species(Registry *reg, const Species *entry);
bool reg_drop_species(Registry *reg, const char *sid);
const Observation *reg_find_obs(const Registry *reg, const char *oid);
StatusCode reg_add_obs(Registry *reg, const Observation *entry);
bool reg_drop_obs(Registry *reg, const char *oid);
bool reg_update_obs(Registry *reg, const Observation *entry);
int reg_obs_slots(const Registry *reg);
const Observation *reg_obs_at(const Registry *reg, int slot);
const int *reg_bucket_slots(const Registry *reg, int species_index, int *count);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const JournalEntry *entry);
int jrn_depth(const Journal *journal);
bool jrn_pop(Journal *journal, JournalEntry *out);
bool jrn_empty(const Journal *journal);

OpResult ops_register_species(Registry *registry, Journal *journal,
                              const KvMap *kv);
OpResult ops_observe(Registry *registry, Journal *journal, const KvMap *kv);
OpResult ops_update(Registry *registry, Journal *journal, const KvMap *kv);
OpResult ops_remove(Registry *registry, Journal *journal, const KvMap *kv);
OpResult ops_rollback(Registry *registry, Journal *journal, const KvMap *kv);

StatusCode srch_parse_filters(const KvMap *kv, bool allow_conf, Filters *out);
int srch_select(const Registry *registry, const Filters *filters,
                const Observation **out, int capacity);
int srch_rank(const Registry *registry, int64_t limit, const Filters *filters,
              RankRow *rows, int capacity);

void met_summarize(const Registry *registry, const Observation **items,
                   int count, Summary *out);
void met_render_report(const Summary *summary, char *buffer, size_t capacity);

const char *status_name(StatusCode status);

#endif
