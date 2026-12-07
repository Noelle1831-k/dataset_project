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
#include <errno.h>

#define OBJ_MAX 4
#define ID_MAX 16
#define TOKEN_MAX 96
#define TOKEN_LIMIT 16
#define LINE_MAX_BYTES 4096
#define QUEST_MAX 64
#define SNAP_MAX 1024
#define REWARD_MAX 100000
#define TARGET_MAX 1000
#define AMOUNT_MAX 1000
#define ROLLBACK_MAX 100
#define LIMIT_MAX 50
#define REG_SLOTS 128

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_STATE,
    ST_FULL,
    ST_EMPTY,
    ST_COMMAND
} StatusCode;

typedef enum { QS_ACTIVE = 0, QS_READY = 1, QS_COMPLETED = 2 } QuestState;
typedef enum { SORT_ID = 0, SORT_REWARD = 1, SORT_PROGRESS = 2 } SortKey;
typedef enum { DIR_ASC = 0, DIR_DESC = 1 } SortDir;

typedef struct {
    char id[ID_MAX + 1];
    int64_t reward;
    int64_t target[OBJ_MAX];
    int64_t progress[OBJ_MAX];
    int objective_count;
    int status;
} Quest;

typedef struct {
    bool has_status;
    int status;
    int64_t min_reward;
    int64_t max_reward;
    int sort_key;
    int direction;
    int64_t limit;
} FilterSpec;

typedef struct {
    Quest items[QUEST_MAX];
    int size;
    int slots[REG_SLOTS];
} Registry;

typedef struct {
    Registry registry;
    int64_t xp;
    int64_t revision;
} State;

typedef struct {
    State cells[SNAP_MAX + 1];
    int length;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t xp;
    int64_t revision;
} Engine;

typedef struct {
    int count;
    int overflow;
    char token[TOKEN_LIMIT][TOKEN_MAX];
} LexLine;

const char *st_name(StatusCode code);
void met_error(StatusCode code);

StatusCode lex_tokenize_line(const char *line, LexLine *out);
StatusCode lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_id(const char *token, char output[ID_MAX + 1]);
StatusCode lex_parse_targets(const char *token, int64_t *targets, int *count, int max_count);
StatusCode lex_parse_filters(char **tokens, int count, FilterSpec *spec);

int64_t dom_total_target(const Quest *quest);
int64_t dom_total_progress(const Quest *quest);
int64_t dom_percent_bps(const Quest *quest);
bool dom_all_objectives_done(const Quest *quest);
void dom_refresh_status(Quest *quest);
const char *dom_status_name(int status);
int dom_status_value(const char *name);
StatusCode dom_build_quest(Quest *quest, const char *id, int64_t reward,
                           const int64_t *targets, int target_count);
StatusCode dom_validate_progress(const Quest *quest, int objective_index,
                                 int64_t amount, int64_t *applied);
void dom_print_row(const Quest *quest);

void reg_init(Registry *registry);
int reg_size(const Registry *registry);
Quest *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Quest *quest);
int64_t reg_status_count(const Registry *registry, int status);
int64_t reg_reward_total(const Registry *registry);

void jrn_init(Journal *journal, const State *initial);
bool jrn_can_capture(const Journal *journal);
StatusCode jrn_capture(Journal *journal, const State *state);
StatusCode jrn_restore(const Journal *journal, int64_t revision, State *out);
void jrn_truncate(Journal *journal, int64_t revision);
int jrn_length(const Journal *journal);

void ops_init(Engine *engine);
void ops_register(Engine *engine, const char *id, int64_t reward,
                  const int64_t *targets, int target_count);
void ops_advance(Engine *engine, const char *id, int objective_no, int64_t amount);
void ops_complete(Engine *engine, const char *id);
void ops_rollback(Engine *engine, int64_t steps);

void srch_filter(const Quest *quests, int count, const FilterSpec *spec);
void srch_leaderboard(const Quest *quests, int count, int64_t limit);

void met_report(const Quest *quests, int count, int64_t xp);

void app_dispatch(Engine *engine, const char *command, char **args, int arg_count);
int app_run(void);

#endif
