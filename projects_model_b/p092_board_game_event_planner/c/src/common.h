#ifndef PLANNER_COMMON_H
#define PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define WORD_CAP 33
#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_CAP 96
#define LEX_MAX_FIELDS 16
#define LEX_KEY_CAP 16
#define LEX_CMD_CAP 24
#define MAX_EVENTS 512
#define MAX_GAMES 512
#define MAX_ATTENDEES 64
#define MAX_PLANS 128
#define MAX_OUT_LINES 600
#define MAX_OUT_LINE 256

typedef enum {
    ST_OK = 0,
    ST_BAD_SYNTAX,
    ST_BAD_ARG,
    ST_UNKNOWN_COMMAND,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_CAPACITY,
    ST_DUPLICATE_PLAYER,
    ST_PLAYER_RANGE,
    ST_DURATION,
    ST_GAME_PLANNED,
    ST_MISSING_ATTENDEE,
    ST_NO_PLAN,
    ST_LIMIT
} StatusCode;

const char *status_code(StatusCode status);

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_TOKEN_CAP];
    int count;
} LexTokens;

typedef struct {
    char name[LEX_CMD_CAP];
    char keys[LEX_MAX_FIELDS][LEX_KEY_CAP];
    char values[LEX_MAX_FIELDS][LEX_TOKEN_CAP];
    int field_count;
} LexCommand;

typedef struct {
    int64_t seq;
    char game_id[WORD_CAP];
    int64_t players;
    int64_t minutes;
    int64_t complexity;
} Plan;

typedef struct {
    char game_id[WORD_CAP];
    char name[WORD_CAP];
    int64_t min_players;
    int64_t max_players;
    int64_t minutes;
    int64_t complexity;
} Game;

typedef struct {
    char event_id[WORD_CAP];
    char name[WORD_CAP];
    int64_t day;
    int64_t duration;
    int64_t capacity;
    char attendees[MAX_ATTENDEES][WORD_CAP];
    int attendee_count;
    Plan plans[MAX_PLANS];
    int plan_count;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    Game games[MAX_GAMES];
    int game_count;
    int64_t sequence;
} Registry;

typedef struct {
    char event_id[WORD_CAP];
    Plan plans[MAX_PLANS];
    int count;
} JournalStack;

typedef struct {
    JournalStack stacks[MAX_EVENTS];
    int count;
} Journal;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_LINE];
    int count;
} OutputLines;

StatusCode lex_split(const char *line, LexTokens *tokens);
StatusCode lex_decode(const LexTokens *tokens, LexCommand *command);
const char *lex_value(const LexCommand *command, const char *key);
StatusCode lex_require_fields(const LexCommand *command,
                              const char *const required[], int required_count,
                              const char *const optional[], int optional_count);
StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_word(const char *token, char out[WORD_CAP]);

StatusCode dom_make_event(const LexCommand *command, Event *event);
StatusCode dom_make_game(const LexCommand *command, Game *game);
StatusCode dom_add_attendee(Event *event, const char *player);
StatusCode dom_remove_attendee(Event *event, const char *player);
StatusCode dom_validate_plan(const Event *event, const Game *game,
                             int64_t *players);

void reg_init(Registry *registry);
StatusCode reg_add_event(Registry *registry, const Event *event);
StatusCode reg_add_game(Registry *registry, const Game *game);
Event *reg_event(Registry *registry, const char *event_id);
Game *reg_game(Registry *registry, const char *game_id);
int64_t reg_next_sequence(Registry *registry);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *event_id, const Plan *plan);
void jrn_drop(Journal *journal, const char *event_id, int64_t seq);
bool jrn_undo(Journal *journal, const char *event_id, Plan *result);

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsContext;

void ops_init(OpsContext *context, Registry *registry, Journal *journal);
StatusCode ops_create_event(OpsContext *context, const LexCommand *command,
                            OutputLines *out);
StatusCode ops_create_game(OpsContext *context, const LexCommand *command,
                           OutputLines *out);
StatusCode ops_join(OpsContext *context, const LexCommand *command,
                    OutputLines *out);
StatusCode ops_plan(OpsContext *context, const LexCommand *command,
                    OutputLines *out);
StatusCode ops_cancel(OpsContext *context, const LexCommand *command,
                      OutputLines *out);
StatusCode ops_undo(OpsContext *context, const LexCommand *command,
                    OutputLines *out);

StatusCode srch_eligible(const Registry *registry, const Event *event,
                         int64_t max_complexity, int64_t max_minutes,
                         Game games[MAX_GAMES], int *count);
void srch_top(const Event *event, Plan plans[MAX_PLANS], int limit, int *count);
StatusCode srch_render_recs(const char *event_id, const Game games[MAX_GAMES],
                            int count, OutputLines *out);
StatusCode srch_render_top(const char *event_id, const Plan plans[MAX_PLANS],
                           int count, OutputLines *out);

typedef struct {
    int64_t attendees;
    int64_t capacity;
    int64_t plans;
    int64_t total_minutes;
    int64_t complexity_bp;
    int64_t median_minutes;
} MetSummary;

void met_evaluate(const Event *event, MetSummary *summary);
StatusCode met_render_summary(const Event *event, const MetSummary *summary,
                              OutputLines *out);
bool out_add(OutputLines *out, const char *line);

#endif
