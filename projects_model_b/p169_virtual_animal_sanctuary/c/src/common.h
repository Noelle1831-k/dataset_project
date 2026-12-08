#ifndef SANCTUARY_COMMON_H
#define SANCTUARY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ANIMALS 128
#define MAX_PAIRS 8
#define LINE_LEN 1024
#define COMMAND_LEN 24
#define KEY_LEN 20
#define VALUE_LEN 40
#define NAME_LEN 13
#define SPECIES_LEN 8
#define HABITAT_LEN 8
#define HABITAT_COUNT 4
#define JOURNAL_LIMIT 512
#define OUT_LEN 256

#define STATUS_ACTIVE 0
#define STATUS_RELEASED 1
#define WELLBEING_CAP 100
#define RELEASE_FLOOR 80
#define CONSERVATION_SCALE 10000
#define OUTLIER_BAND 20

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUP,
    ST_CAPACITY,
    ST_STATE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} Args;

typedef struct {
    char ident[NAME_LEN];
    char species[SPECIES_LEN];
    char habitat[HABITAT_LEN];
    int64_t health;
    int64_t wellness;
    int64_t care_units;
    int status;
} Animal;

typedef struct {
    Animal animals[MAX_ANIMALS];
    int count;
    int64_t active;
    int64_t released;
    int64_t occupancy[HABITAT_COUNT];
} Snapshot;

typedef struct {
    Animal animals[MAX_ANIMALS];
    int count;
    int64_t active;
    int64_t released;
    int64_t occupancy[HABITAT_COUNT];
} Registry;

typedef struct {
    Snapshot *slots;
    int capacity;
    int head;
    int count;
    int64_t replays;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

typedef struct {
    int has_species;
    char species[SPECIES_LEN];
    int has_habitat;
    char habitat[HABITAT_LEN];
    int has_status;
    char status[KEY_LEN];
    int has_min_wellness;
    int64_t min_wellness;
} FilterArgs;

extern const char *const K_SPECIES[5];
extern const int K_SPECIES_COUNT;
extern const char *const K_HABITATS[4];
extern const int K_HABITATS_COUNT;
extern const char *const K_CARE_KINDS[3];
extern const int K_CARE_KINDS_COUNT;
extern const char *const K_STATUSES[2];
extern const int K_STATUSES_COUNT;

StatusCode lex_parse(const char *line, char *command, Args *args);
const char *lex_status_code(StatusCode status);
const char *lex_args_get(const Args *args, const char *key);
bool lex_args_has(const Args *args, const char *key);
StatusCode lex_validate_keys(const Args *args, const char *const *allowed, int count);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *text, char *out);
StatusCode lex_decode_choice(const char *text, const char *const *choices, int count,
                             char *out);

Animal dom_build_animal(const char *ident, const char *species, const char *habitat,
                        int64_t health);
int64_t dom_score(const Animal *animal);
void dom_apply_care(Animal *animal, const char *kind, int64_t units);
bool dom_can_release(const Animal *animal);
bool dom_is_outlier(int64_t wellness, int64_t mean);
int dom_habitat_index(const char *habitat);
int64_t dom_capacity(const char *habitat);
void dom_care_gains(const char *kind, int64_t *wellness, int64_t *health);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *ident);
bool reg_add(Registry *registry, const Animal *animal);
bool reg_mark_released(Registry *registry, int index);
int64_t reg_occupancy(const Registry *registry, const char *habitat);
void reg_snapshot(const Registry *registry, Snapshot *snap);
void reg_restore(Registry *registry, const Snapshot *snap);
int64_t reg_size(const Registry *registry);

StatusCode jrn_init(Journal *journal, int capacity);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snap);
int jrn_depth(const Journal *journal);
StatusCode jrn_replay(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_rescue(Engine *engine, const char *ident, const char *species,
                      const char *habitat, int64_t health, char *out, size_t out_len);
StatusCode ops_care(Engine *engine, const char *ident, const char *kind, int64_t units,
                    char *out, size_t out_len);
StatusCode ops_release(Engine *engine, const char *ident, char *out, size_t out_len);
StatusCode ops_conservation(const Registry *registry, int64_t *out);

bool srch_matches(const Animal *animal, const FilterArgs *filter);
int srch_filter(const Registry *registry, const FilterArgs *filter, Animal *out, int max);
int srch_rank(const Registry *registry, int top, Animal *out, int max);
void srch_build_filter(const Args *args, FilterArgs *filter);

void met_render_row(const Animal *animal, char *out, size_t out_len);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_p90(const int64_t *values, int count);
void met_summarize(const Registry *registry, char *out, size_t out_len);
void met_sort_values(int64_t *values, int count);

#endif
