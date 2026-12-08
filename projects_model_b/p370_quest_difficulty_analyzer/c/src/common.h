#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_QUESTS 4096
#define MAX_JOURNAL 4096
#define MAX_FIELDS 8
#define MAX_COMMAND 16
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_ID 25
#define MAX_INPUT 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Field;

typedef struct {
    char command[MAX_COMMAND];
    Field fields[MAX_FIELDS];
    int field_count;
} Command;

typedef struct {
    char id[MAX_ID];
    int tier;
    int enemy;
    int skills;
    int time;
} Quest;

typedef struct {
    Quest items[MAX_QUESTS];
    int size;
    int registered;
    int removed;
} Registry;

typedef struct {
    char kind[12];
    bool has_before;
    bool has_after;
    Quest before;
    Quest after;
} Transaction;

typedef struct {
    Transaction items[MAX_JOURNAL];
    int size;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

StatusCode lex_decode(const char *line, Command *command);
bool lex_is_upper_word(const char *text);
bool lex_parse_int(const char *raw, int64_t *out);
const Field *cmd_field(const Command *command, const char *key);

bool dom_valid_id(const char *id);
StatusCode dom_require_int(const char *name, const char *raw, int *out);
StatusCode dom_build(const Command *command, Quest *out);
StatusCode dom_changed(const Quest *base, const Command *command, Quest *out);
int dom_score(const Quest *quest);
const char *dom_band(const Quest *quest);
const char *dom_alert(const Quest *quest);
void dom_line(const Quest *quest, char *buffer, size_t capacity);
bool dom_same(const Quest *left, const Quest *right);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
Quest *reg_items(Registry *registry);
int reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Quest *quest);
StatusCode reg_replace(Registry *registry, const Quest *quest);
StatusCode reg_remove(Registry *registry, int index, Quest *removed);
StatusCode reg_restore(Registry *registry, const Quest *quest);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *kind,
                      const Quest *before, const Quest *after);
int jrn_rollback(Journal *journal, Registry *registry, int limit);
int jrn_size(const Journal *journal);

StatusCode srch_filter(Registry *registry, const Command *command,
                        Quest *output, int *out_count);
StatusCode srch_leaderboard(Registry *registry, int k,
                            Quest *output, int *out_count);

int64_t met_mean(const Quest *quests, int count);
int64_t met_median(const Quest *quests, int count);
int64_t met_percentile(const Quest *quests, int count, int pct);
void met_render_quests(const Quest *quests, int count, const char *label);
StatusCode met_render_leaderboard(const Quest *quests, int count);
int met_band_count(const Quest *quests, int count, const char *band);

void ops_init(Engine *engine);
StatusCode ops_execute(Engine *engine, const Command *command);
StatusCode ops_register(Engine *engine, const Command *command);
StatusCode ops_update(Engine *engine, const Command *command);
StatusCode ops_remove(Engine *engine, const Command *command);
StatusCode ops_filter(Engine *engine, const Command *command);
StatusCode ops_leaderboard(Engine *engine, const Command *command);
StatusCode ops_rollback(Engine *engine, const Command *command);
