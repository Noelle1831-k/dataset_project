#ifndef PARTY_COMMON_H
#define PARTY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 24
#define MAX_HEROES 256
#define MAX_PARTIES 96
#define MAX_PARTY_MEMBERS 5
#define MAX_JOURNAL 512
#define MAX_ARGS 8

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_BOUNDS,
    ST_BAD_ROLE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_PARTY_SIZE,
    ST_MEMBER_DUP,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char role[10];
    int64_t power;
    int64_t synergy;
    int64_t registered_step;
} Hero;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char members[MAX_PARTY_MEMBERS][MAX_ID_LEN + 1];
    int member_count;
    int64_t formed_step;
} Party;

typedef struct {
    Hero heroes[MAX_HEROES];
    int hero_count;
} Registry;

typedef struct {
    Party parties[MAX_PARTIES];
    int party_count;
} PartyMap;

typedef struct {
    int step;
    char label[24];
    Registry registry;
    PartyMap parties;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    char key[32];
    char value[160];
} KeyValue;

typedef struct {
    int64_t score;
    int64_t avg_power;
    int64_t avg_synergy;
    int64_t coverage;
    int64_t median;
} ScoreParts;

typedef struct {
    int rank;
    char party_id[MAX_ID_LEN + 1];
    int64_t score;
    int64_t formed_step;
} RankRow;

typedef struct {
    Registry registry;
    PartyMap parties;
    Journal journal;
} Engine;

StatusCode lex_is_blank(const char *line);
StatusCode lex_parse_line(const char *line, char *command, size_t command_size,
                          KeyValue *args, int *arg_count, char *error);
StatusCode lex_require_id(const char *raw, char *value, char *error);
StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high,
                          int64_t *value, char *error);
StatusCode lex_decode_list(const char *raw, char ids[][MAX_ID_LEN + 1],
                           int *count, char *error);

StatusCode dom_make_hero(const char *id, const char *role, int64_t power,
                         int64_t synergy, int64_t step, Hero *hero, char *error);
StatusCode dom_make_party(const char *id, char ids[][MAX_ID_LEN + 1], int count,
                          int64_t step, Party *party, char *error);
int64_t dom_clamp_score(int64_t value);

StatusCode reg_add(Registry *reg, const Hero *hero, char *error);
Hero *reg_find(Registry *reg, const char *id);
const Hero *reg_find_const(const Registry *reg, const char *id);
int reg_size(const Registry *reg);
StatusCode reg_update(Registry *reg, const char *id, bool set_power,
                      int64_t power, bool set_synergy, int64_t synergy,
                      Hero *updated, char *error);
StatusCode reg_remove(Registry *reg, const char *id, Hero *removed,
                      char *error);
Party *reg_party_find(PartyMap *parties, const char *id);
StatusCode reg_party_add(PartyMap *parties, const Party *party, char *error);
void reg_party_drop(PartyMap *parties, int index);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *reg,
                      const PartyMap *parties, const char *label);
bool jrn_restore(Journal *journal, int64_t step, Registry *reg,
                 PartyMap *parties);
int64_t jrn_current(const Journal *journal);
int jrn_size(const Journal *journal);

StatusCode met_score_components(const Hero *heroes, int count,
                                ScoreParts *parts);
void met_format_eval(char *buffer, size_t size, const char *party_id,
                     int count, const ScoreParts *parts);
void met_print_rank(const RankRow *rows, int count);

void srch_rank(const PartyMap *parties, const Registry *reg, int limit,
               RankRow *rows, int *row_count);

StatusCode ops_check_keys(const KeyValue *args, int arg_count,
                          const char *const *allowed, const char *const *required,
                          int allowed_count, int required_count, char *error);
StatusCode ops_engine_init(Engine *engine, char *error);
void ops_engine_free(Engine *engine);
StatusCode ops_execute(Engine *engine, const char *command,
                       const KeyValue *args, int arg_count, char *output,
                       size_t output_size, char *error);

#endif
