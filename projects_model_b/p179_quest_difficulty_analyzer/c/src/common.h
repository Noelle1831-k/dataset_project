#ifndef QUEST_COMMON_H
#define QUEST_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define QUEST_LINE_MAX 4096
#define QUEST_TOKEN_MAX 64
#define QUEST_FIELD_MAX 12
#define QUEST_ID_MAX 12
#define QUEST_REGISTRY_MAX 512
#define QUEST_HISTORY_MAX 64

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_BAD_ID,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_NO_HISTORY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char command[32];
    char fields[QUEST_FIELD_MAX][QUEST_TOKEN_MAX];
    size_t field_count;
} Lexed;

typedef struct {
    char qid[QUEST_ID_MAX + 1];
    int64_t base;
    int64_t enemy;
    int64_t skills;
    int64_t minutes;
    int64_t risk;
} Quest;

typedef struct {
    Quest items[QUEST_REGISTRY_MAX];
    size_t count;
} Registry;

typedef enum {
    JRN_REGISTER = 1,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    char qid[QUEST_ID_MAX + 1];
    bool has_before;
    bool has_after;
    Quest before;
    Quest after;
} JournalEntry;

typedef struct {
    JournalEntry items[QUEST_HISTORY_MAX];
    size_t count;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

typedef struct {
    int64_t count;
    int64_t average;
    int64_t minimum;
    int64_t maximum;
    int64_t median;
    int64_t p90;
    int64_t alerts;
    int64_t outliers;
    int64_t tiers[5];
} Summary;

bool lex_read(const char *raw, Lexed *out);
bool lex_identifier(const char *text);
bool lex_parse_int(const char *text, int64_t *out);
bool lex_bounded_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_arity(const Lexed *line, size_t expected);
const char *lex_status_code(StatusCode status);

int64_t dom_score(const Quest *quest);
const char *dom_tier(const Quest *quest);
const char *dom_advice(const Quest *quest);
bool dom_build_quest(const char *qid, int64_t base, int64_t enemy, int64_t skills,
                     int64_t minutes, int64_t risk, Quest *out);

void reg_init(Registry *registry);
size_t reg_count(const Registry *registry);
Quest *reg_find(Registry *registry, const char *qid);
const Quest *reg_find_const(const Registry *registry, const char *qid);
bool reg_put(Registry *registry, const Quest *quest);
bool reg_remove(Registry *registry, const char *qid);
size_t reg_copy_all(const Registry *registry, Quest *out);
void reg_tier_counts(const Registry *registry, int64_t out[5]);

void jrn_init(JournalLog *journal);
bool jrn_record(JournalLog *journal, JournalKind kind, const Quest *before,
                const Quest *after);
size_t jrn_available(const JournalLog *journal);
bool jrn_undo(JournalLog *journal, Registry *registry);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const Lexed *line, Quest *created);
StatusCode ops_update(OperationEngine *engine, const Lexed *line, Quest *updated);
StatusCode ops_remove(OperationEngine *engine, const Lexed *line, Quest *removed);
StatusCode ops_evaluate(OperationEngine *engine, const Lexed *line, Quest *quest,
                        bool *alert);
StatusCode ops_rollback(OperationEngine *engine, const Lexed *line, int64_t *undone);

int srch_compare_difficulty(const void *left, const void *right);
void srch_by_difficulty(Quest *quests, size_t count);
size_t srch_leaderboard(const Registry *registry, int64_t limit, Quest *out);
size_t srch_tier_roster(const Registry *registry, const char *tier, Quest *out);

void met_summarize(const Registry *registry, Summary *summary);
void met_format(const Summary *summary, char *out, size_t capacity);

#endif
