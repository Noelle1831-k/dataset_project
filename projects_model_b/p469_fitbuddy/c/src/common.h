#ifndef FITBUDDY_COMMON_H
#define FITBUDDY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_USERS 64
#define MAX_USER_ENTRIES 256
#define MAX_JOURNAL 2048
#define MAX_TOKENS 20
#define MAX_RESPONSE_LINES 24
#define MAX_LINE_BYTES 256
#define MAX_INPUT_BYTES 8192

#define ALERT_LOAD 600
#define LEVEL_MIN 1
#define LEVEL_MAX 5
#define EQUIP_MAX 31

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_DOMAIN,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS
} StatusCode;

typedef struct {
    char rows[MAX_RESPONSE_LINES][MAX_LINE_BYTES];
    int count;
} Response;

typedef struct {
    char ex_id[8];
    int64_t minutes;
    int64_t rpe;
    int64_t load;
    char muscle[16];
} WorkoutEntry;

typedef struct {
    char uid[16];
    char goal[4];
    int level;
    int equipment;
    int64_t total_load;
    int64_t sessions;
    WorkoutEntry entries[MAX_USER_ENTRIES];
    int entry_count;
} User;

typedef struct {
    char ex_id[8];
    char muscle[16];
    int intensity;
    int equipment;
    unsigned goals;
} Exercise;

typedef struct {
    User users[MAX_USERS];
    int count;
} Registry;

typedef struct {
    char kind[12];
    char uid[16];
    User *before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

const char *st_code(StatusCode status);
void resp_init(Response *response);
void resp_add(Response *response, const char *line);

int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_require_argc(int count, int expected);
StatusCode lex_int(const char *token, int64_t *value);
StatusCode lex_uid(const char *token);
StatusCode lex_choice(const char *token, const char *const *options,
                      int option_count, char *output, size_t capacity);
void lex_upper(const char *token, char *output, size_t capacity);

const Exercise *dom_catalog(int *count);
const Exercise *dom_find_exercise(const char *ex_id);
unsigned dom_goal_bit(const char *goal);
bool dom_supports_goal(const Exercise *exercise, const char *goal);
StatusCode dom_validate_goal(const char *token, char *goal);
StatusCode dom_validate_level(int64_t value, int *level);
StatusCode dom_validate_equipment(int64_t value, int *equipment);
StatusCode dom_build_user(const char *uid, const char *goal_token,
                          int64_t level, int64_t equipment, User *user);
int dom_goal_rank(const char *goal, const char *muscle);
int64_t dom_load_for(const Exercise *exercise, int64_t minutes, int64_t rpe);

void reg_init(Registry *registry);
User *reg_find(Registry *registry, const char *uid);
StatusCode reg_add(Registry *registry, const User *user);
StatusCode reg_put(Registry *registry, const User *user);
bool reg_remove(Registry *registry, const char *uid);
int reg_count(const Registry *registry);
int reg_catalog_count(void);

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *kind, const char *uid,
                const User *before);
int jrn_size(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, Registry *registry,
                        int64_t requested, int64_t *applied);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const char *uid_token,
                        const char *goal_token, const char *level_token,
                        const char *equip_token, Response *response);
StatusCode ops_log(OperationEngine *engine, const char *uid_token,
                   const char *ex_token, const char *minute_token,
                   const char *rpe_token, Response *response);
StatusCode ops_plan(OperationEngine *engine, const char *uid_token,
                    Response *response);

StatusCode srch_filter(const char *goal_token, const char *level_token,
                       const char *equip_token, Response *response);
StatusCode srch_leaderboard(const Registry *registry, const char *count_token,
                            Response *response);

StatusCode met_report(Registry *registry, const char *uid_token,
                      Response *response);

StatusCode cmd_execute(OperationEngine *engine, char **tokens, int count,
                       Response *response);

#endif
