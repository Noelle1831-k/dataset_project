#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 17
#define MAX_NAME 25
#define ENUM_BUF 12
#define MAX_TOKENS 10
#define MAX_ENTRIES 6
#define MAX_EXERCISES 256
#define MAX_PROFILES 128
#define MAX_ROUTINES 256
#define MAX_LOGS 2048
#define JOURNAL_CAP 50

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_TYPE,
    ERR_RANGE,
    ERR_DUP,
    ERR_NOTFOUND,
    ERR_NOEXERCISE,
    ERR_NOPROFILE,
    ERR_MISMATCH,
    ERR_UNKNOWN
} ErrCode;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char muscle[ENUM_BUF];
    int minutes;
    int intensity;
    char equip[ENUM_BUF];
} Exercise;

typedef struct {
    char uid[MAX_ID];
    int level;
    char goal[ENUM_BUF];
    int minutes;
    char equip[ENUM_BUF];
} Profile;

typedef struct {
    char rid[MAX_ID];
    char uid[MAX_ID];
    char entries[MAX_ENTRIES][MAX_ID];
    int entry_count;
    int minutes;
    int load;
    char focus[ENUM_BUF];
} Routine;

typedef struct {
    char uid[MAX_ID];
    char rid[MAX_ID];
    int minutes;
    int effort;
    int score;
} LogEntry;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    Profile profiles[MAX_PROFILES];
    int profile_count;
    Routine routines[MAX_ROUTINES];
    int routine_count;
    LogEntry logs[MAX_LOGS];
    int log_count;
} Registry;

typedef struct {
    Registry *registry;
    Registry *slots[JOURNAL_CAP];
    int depth;
} Journal;

typedef struct {
    char id[MAX_ID];
    int minutes;
    int intensity;
    char equip[ENUM_BUF];
} UpdatePatch;

typedef struct {
    char uid[MAX_ID];
    char rid[MAX_ID];
    int minutes;
    int effort;
} LogArgs;

typedef struct {
    char uid[MAX_ID];
    int64_t score;
    int64_t minutes;
    int logs;
} LeaderRow;

int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_parse_int(const char *text, int64_t *out);
bool lex_parse_id(const char *text, char *out, size_t cap);
bool lex_parse_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t cap);
bool lex_parse_name(const char *text, char *out, size_t cap);
bool lex_in_range(int64_t value, int64_t low, int64_t high);

ErrCode dom_build_exercise(char **args, Exercise *out);
ErrCode dom_build_update(char **args, UpdatePatch *out);
ErrCode dom_build_profile(char **args, Profile *out);
ErrCode dom_build_log_args(char **args, LogArgs *out);
int dom_target_intensity(const Profile *profile);
ErrCode dom_build_routine(const char *rid, const Profile *profile,
                          const Exercise *library, int count, Routine *out);

void reg_init(Registry *registry);
void reg_snapshot(const Registry *source, Registry *target);
void reg_restore(Registry *target, const Registry *source);
Exercise *reg_find_exercise(Registry *registry, const char *id);
Profile *reg_find_profile(Registry *registry, const char *uid);
Routine *reg_find_routine(Registry *registry, const char *rid);
ErrCode reg_add_exercise(Registry *registry, const Exercise *exercise, int *total);
ErrCode reg_update_exercise(Registry *registry, const UpdatePatch *patch, Exercise *saved);
void reg_put_profile(Registry *registry, const Profile *profile);
ErrCode reg_add_routine(Registry *registry, const Routine *routine);
void reg_add_log(Registry *registry, const LogEntry *entry);

void jrn_init(Journal *journal, Registry *registry);
void jrn_record(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_can_undo(const Journal *journal, int steps);
int jrn_undo(Journal *journal, int steps);
void jrn_free(Journal *journal);

ErrCode ops_add(Registry *registry, Journal *journal, char **args);
ErrCode ops_update(Registry *registry, Journal *journal, char **args);
ErrCode ops_profile(Registry *registry, Journal *journal, char **args);
ErrCode ops_gen(Registry *registry, Journal *journal, char **args);
ErrCode ops_filter(Registry *registry, char **args);
ErrCode ops_log(Registry *registry, Journal *journal, char **args);
ErrCode ops_report(Registry *registry, char **args);
ErrCode ops_leaderboard(Registry *registry, char **args);
ErrCode ops_rollback(Registry *registry, Journal *journal, char **args);

int srch_filter(const Registry *registry, const char *muscle, int maxmin,
                Exercise *out, int cap);
int srch_leaderboard(const Registry *registry, int k, LeaderRow *out, int cap);
void srch_focus(const Registry *registry, const char *uid, char *out, size_t cap);

int64_t met_average(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_score(int minutes, int effort, int planned);
ErrCode met_report(const Registry *registry, const char *uid, char *out, size_t cap);
void met_render_filter(const Exercise *rows, int count);
void met_render_leaderboard(const LeaderRow *rows, int count);

const char *err_name(ErrCode code);

#endif
