#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define ID_BUF 17
#define ROLE_BUF 8
#define MAX_CHARS 256
#define MAX_PARTIES 128
#define MAX_MEMBERS 5
#define MAX_JOURNAL 32
#define MAX_TOP_K 128
#define LINE_MAX_CHARS 512
#define MAX_TOKENS 24
#define MAX_ARGS 12
#define RESULT_BUF 320
#define ERROR_BUF 160
#define POWER_MIN 0
#define POWER_MAX 1000
#define TIER_MIN 1
#define TIER_MAX 5

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char cid[ID_BUF];
    char role[ROLE_BUF];
    int64_t power;
    int64_t synergy;
    int64_t tier;
    bool active;
} Character;

typedef struct {
    char pid[ID_BUF];
    char members[MAX_MEMBERS][ID_BUF];
    int member_count;
    bool active;
} Party;

typedef struct {
    Character chars[MAX_CHARS];
    int char_count;
    Party parties[MAX_PARTIES];
    int party_count;
} Registry;

typedef struct {
    Registry state;
} Snapshot;

typedef struct {
    char *key;
    char *value;
} Arg;

typedef struct {
    char *cmd;
    Arg args[MAX_ARGS];
    int arg_count;
    char error[ERROR_BUF];
} ParsedLine;

typedef struct {
    char pid[ID_BUF];
    int64_t score;
    int64_t avg_power;
    int64_t avg_sync;
    int64_t roles;
    int64_t harmony;
    int64_t members;
} Entry;

typedef struct {
    int64_t chars;
    int64_t parties;
    int64_t mean_power;
    int64_t median_power;
    int64_t mean_sync;
    int64_t top_score;
    char top_pid[ID_BUF];
} Stats;

typedef struct {
    bool ok;
    StatusCode status;
    char line[RESULT_BUF];
} Result;

typedef struct Journal Journal;

struct Journal {
    Snapshot *entries;
    int count;
    int start;
};

typedef struct {
    Registry *reg;
    struct Journal *journal;
} OpEngine;

/* lexer */
void lex_split(char *text, char **tokens, int max_tokens, int *count);
bool lex_decode_int(const char *raw, int64_t *out);
bool lex_valid_id(const char *raw);
bool lex_is_role(const char *role);
void lex_parse_line(char *text, ParsedLine *line);
const char *lex_arg(const ParsedLine *line, const char *key);
bool lex_check_keys(const ParsedLine *line, const char *const *allowed, int allowed_count, const char **extra);
bool lex_int_arg(const ParsedLine *line, const char *key, int64_t *out);
bool lex_role_arg(const ParsedLine *line, char *role, size_t cap);

/* domain */
bool dom_stat_in_range(int64_t value);
bool dom_tier_in_range(int64_t value);
bool dom_build_character(const char *cid, const char *role, int64_t power, int64_t synergy, int64_t tier, Character *out);
bool dom_build_party(const char *pid, char members[][ID_BUF], int member_count, Party *out);

/* registry */
int reg_count_chars(const Registry *reg);
int reg_count_parties(const Registry *reg);
Character *reg_find_char(Registry *reg, const char *cid);
const Character *reg_find_char_const(const Registry *reg, const char *cid);
Party *reg_find_party(Registry *reg, const char *pid);
int reg_slot_for(const Registry *reg, const char *cid);
bool reg_add_char(Registry *reg, const Character *ch);
int reg_drop_char(Registry *reg, const char *cid);
bool reg_add_party(Registry *reg, const Party *party);
/* journal */
Journal *jrn_create(void);
void jrn_destroy(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_record(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, int steps);

/* ops */
Result ops_register(OpEngine *eng, const ParsedLine *line);
Result ops_update(OpEngine *eng, const ParsedLine *line);
Result ops_remove(OpEngine *eng, const ParsedLine *line);
Result ops_form(OpEngine *eng, const ParsedLine *line);
Entry ops_score(const Party *party, const Character *members, int count);
void ops_alerts(const Entry *entry, char *buf, size_t cap);
void ops_render_eval(const Entry *entry, char *buf, size_t cap);

/* search */
int srch_resolve_members(const Registry *reg, const Party *party, Character *out, int cap);
int srch_party_entries(const Registry *reg, Entry *out, int cap);
void srch_sort_entries(Entry *entries, int count);
int srch_leaderboard(const Registry *reg, int64_t limit, Entry *out, int cap);
bool srch_top_entry(const Registry *reg, Entry *out);

/* metrics */
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
void met_build_stats(const Registry *reg, Stats *out);
void met_render_stats(const Stats *stats, char *buf, size_t cap);
void met_render_rank(int index, const Entry *entry, char *buf, size_t cap);

#endif
