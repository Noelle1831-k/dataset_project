#ifndef TEAMMANAGER_COMMON_H
#define TEAMMANAGER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TM_MAX_PLAYERS 128
#define TM_MAX_HISTORY 1024
#define TM_MAX_FIELDS 8
#define TM_MAX_LINE 1024
#define TM_MAX_OUT_LINES 64
#define TM_MAX_OUT_TEXT 320
#define TM_ID_CAP 17
#define TM_ROLE_CAP 5
#define TM_NAME_CAP 20
#define TM_KEY_CAP 20
#define TM_VALUE_CAP 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_DUP_ID,
    ST_WAGE_CAP,
    ST_BUDGET,
    ST_EMPTY,
    ST_NOT_FOUND,
    ST_NO_HISTORY,
    ST_NO_INIT,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char name[TM_NAME_CAP];
    struct {
        char key[TM_KEY_CAP];
        char value[TM_VALUE_CAP];
    } fields[TM_MAX_FIELDS];
    int count;
} Command;

typedef struct {
    char lines[TM_MAX_OUT_LINES][TM_MAX_OUT_TEXT];
    int count;
} Output;

typedef struct {
    char id[TM_ID_CAP];
    char role[TM_ROLE_CAP];
    int64_t rating;
    int64_t wage;
    int64_t form;
    int64_t trainings;
} Player;

typedef struct {
    Player players[TM_MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    bool initialized;
    int64_t budget;
    int64_t wage_cap;
    Registry registry;
    int64_t tick;
    int64_t points;
    int64_t wins;
    int64_t draws;
    int64_t losses;
} GameState;

typedef struct {
    char label[16];
    GameState state;
} JournalEntry;

typedef struct {
    JournalEntry entries[TM_MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    GameState state;
    Journal journal;
} Engine;

typedef struct {
    int64_t count;
    int64_t wage;
    int64_t avg_rating;
    int64_t median_rating;
    int64_t max_rating;
    int64_t min_rating;
    int64_t avg_form;
} Summary;

bool lex_is_blank(const char *line);
StatusCode lex_parse(const char *line, Command *command);
const char *cmd_get(const Command *command, const char *key);
bool cmd_has(const Command *command, const char *key);
bool lex_only(const Command *command, const char *const allowed[], size_t count);
bool lex_require(const Command *command, const char *const required[], size_t count);
bool lex_int(const char *text, int64_t *value);
bool lex_valid_id(const char *text);
void lex_upper(char *text);
void lex_lower(char *text);
void io_add(Output *output, const char *line);

const char *dom_status_code(StatusCode status);
bool dom_in_range(int64_t value, int64_t low, int64_t high);
bool dom_choice(const char *text, const char *const choices[], size_t count,
                char *chosen, size_t capacity);
void dom_reset_state(GameState *state, int64_t budget, int64_t wage_cap);
void dom_clone_state(GameState *destination, const GameState *source);
void dom_make_player(Player *player, const char *id, const char *role,
                     int64_t rating, int64_t wage, int64_t form);
const char *dom_match_outcome(int64_t margin, int64_t *reward, int64_t *points);

void reg_clear(Registry *registry);
bool reg_add(Registry *registry, const Player *player);
Player *reg_get(Registry *registry, const char *id);
bool reg_has(const Registry *registry, const char *id);
int reg_size(const Registry *registry);
int64_t reg_total_wage(const Registry *registry);

void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const char *label, const GameState *state);
int jrn_length(const Journal *journal);
StatusCode jrn_rewind(Journal *journal, int64_t steps, GameState *restored);

StatusCode ops_init(Engine *engine, const Command *command, Output *output);
StatusCode ops_sign(Engine *engine, const Command *command, Output *output);
StatusCode ops_train(Engine *engine, const Command *command, Output *output);
StatusCode ops_match(Engine *engine, const Command *command, Output *output);
StatusCode ops_rollback(Engine *engine, const Command *command, Output *output);

void srch_filter(const Registry *registry, const char *role,
                 int64_t min_rating, Player selected[], int *count);
void srch_sort(Player players[], int count, const char *field, const char *order);
void srch_top(const Player players[], int count, int64_t limit,
              Player selected[], int *selected_count);

void met_summary(const Registry *registry, Summary *summary);
StatusCode met_report(const GameState *state, const Command *command,
                      Output *output);

#endif
