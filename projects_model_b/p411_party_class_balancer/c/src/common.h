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

#define MAX_ID 12
#define MAX_ROLE 8
#define MAX_ENTITIES 256
#define MAX_JOURNAL 1024
#define MAX_TOKENS 16
#define MAX_TOKEN_TEXT 32
#define MAX_LINE 2048
#define MAX_OUT_LINES 320
#define MAX_OUT_LINE 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char role[MAX_ROLE + 1];
    int64_t power;
    int64_t synergy;
    int64_t cost;
} CharacterClass;

typedef struct {
    CharacterClass items[MAX_ENTITIES];
    int count;
    int64_t lookups;
} Registry;

typedef struct {
    Registry *states[MAX_JOURNAL];
    int depth;
} JournalLog;

typedef struct {
    bool found;
    int64_t value;
    int64_t cost;
    CharacterClass members[4];
    int member_count;
} Recommendation;

typedef struct {
    char parts[MAX_TOKENS][MAX_TOKEN_TEXT];
    int count;
    int malformed;
} TokenList;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_LINE];
    int count;
} Output;

extern const char *const dom_roles[4];
extern const int dom_role_count;
extern const int64_t MAX_POWER_VALUE;
extern const int64_t MAX_SYNERGY_VALUE;
extern const int64_t MIN_COST_VALUE;
extern const int64_t MAX_COST_VALUE;
extern const int64_t MAX_BUDGET_VALUE;

void lex_split(const char *raw, TokenList *tokens);
bool lex_valid_id(const char *token);
bool lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out);
void lex_command(const TokenList *tokens, char *out, size_t capacity);
bool lex_token_count(const TokenList *tokens, int expected);
void lex_lower(const char *value, char *out, size_t capacity);

bool dom_is_role(const char *value);
int dom_role_index(const char *role);
int64_t dom_score(const CharacterClass *entry);
CharacterClass dom_build(const char *id, const char *role, int64_t power,
                         int64_t synergy, int64_t cost);
bool dom_invariants(const CharacterClass *entry);

void reg_init(Registry *reg);
CharacterClass *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const CharacterClass *entry);
bool reg_remove(Registry *reg, const char *id);
bool reg_replace(Registry *reg, const CharacterClass *entry);
int reg_all(Registry *reg, CharacterClass *out, int capacity);
int reg_count(const Registry *reg);
void reg_role_counts(const Registry *reg, int64_t counts[4]);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snapshot);

void jrn_init(JournalLog *journal);
bool jrn_record(JournalLog *journal, const Registry *reg);
int jrn_depth(const JournalLog *journal);
int jrn_rollback(JournalLog *journal, Registry *reg, int64_t amount);
void jrn_dispose(JournalLog *journal);

void out_clear(Output *out);
bool out_add(Output *out, const char *line);
bool out_error(Output *out, const char *code);

StatusCode ops_register(Registry *reg, JournalLog *journal,
                        const TokenList *tokens, Output *out);
StatusCode ops_update(Registry *reg, JournalLog *journal,
                      const TokenList *tokens, Output *out);
StatusCode ops_remove(Registry *reg, JournalLog *journal,
                      const TokenList *tokens, Output *out);
StatusCode ops_rollback(Registry *reg, JournalLog *journal,
                        const TokenList *tokens, Output *out);

int srch_filter(Registry *reg, const char *role, int64_t min_power,
                int64_t max_cost, CharacterClass *out, int capacity);
int srch_leaderboard(Registry *reg, int64_t limit, CharacterClass *out, int capacity);
int srch_candidate_pool(Registry *reg, const char *role,
                        CharacterClass *out, int capacity);
Recommendation srch_recommend(Registry *reg, int64_t budget);

int64_t met_basis_points(int64_t total, int64_t count);
int met_render_filter(Output *out, const CharacterClass *entries, int count);
int met_render_leaderboard(Output *out, const CharacterClass *entries, int count);
int met_render_recommendation(Output *out, const Recommendation *result);
int met_render_report(Output *out, Registry *reg);

#endif
