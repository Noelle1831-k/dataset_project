#ifndef SOCIALBRIDGE_COMMON_H
#define SOCIALBRIDGE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SB_MAX_LINE 1024
#define SB_MAX_ARGS 16
#define SB_KEY_CAP 32
#define SB_VALUE_CAP 256
#define SB_ID_CAP 17
#define SB_NAME_CAP 25
#define SB_TOKEN_CAP 17
#define SB_COMMAND_CAP 16
#define SB_MAX_USERS 512
#define SB_MAX_REQUESTS 1024
#define SB_OUT_LINES 24
#define SB_OUT_CAP 1024
#define SB_MAX_YOE 60
#define SB_MAX_CAPACITY 10
#define ROLE_STUDENT "student"
#define ROLE_PRO "pro"
#define REQUEST_PENDING "pending"
#define REQUEST_ACCEPTED "accepted"
#define REQUEST_DECLINED "declined"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_EXISTS,
    ST_STATE,
    ST_CAPACITY,
    ST_RANGE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[SB_KEY_CAP];
    char value[SB_VALUE_CAP];
} LexArg;

typedef struct {
    bool blank;
    char command[SB_COMMAND_CAP];
    int arg_count;
    LexArg args[SB_MAX_ARGS];
} ParsedLine;

typedef struct {
    char id[SB_ID_CAP];
    char name[SB_NAME_CAP];
    char role[8];
    char field[SB_TOKEN_CAP];
    char city[SB_TOKEN_CAP];
    int64_t yoe;
    int64_t capacity;
    bool active;
} Profile;

typedef struct {
    char rid[SB_ID_CAP];
    char mentor[SB_ID_CAP];
    char mentee[SB_ID_CAP];
    char status[10];
} Request;

typedef struct {
    int user_count;
    int request_count;
    Profile *users;
    Request *requests;
} Snapshot;

typedef struct {
    Profile users[SB_MAX_USERS];
    Request requests[SB_MAX_REQUESTS];
    int user_count;
    int request_count;
} Registry;

typedef struct {
    char label[24];
    Snapshot snapshot;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char lines[SB_OUT_LINES][SB_OUT_CAP];
    int count;
} OutputBlock;

StatusCode lex_parse_line(const char *raw, ParsedLine *out);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_enum(const char *text, const char *const *allowed, int count,
                           char *out, size_t cap);
StatusCode lex_decode_word(const char *text, size_t maximum, char *out, size_t cap);
StatusCode lex_require_keys(const ParsedLine *line, const char *const *required, int required_count,
                            const char *const *optional, int optional_count);
const char *lex_arg(const ParsedLine *line, const char *key);
const char *lex_status_name(StatusCode status);

StatusCode dom_build_profile(const char *uid, const char *name, const char *role,
                             const char *field, const char *city, int64_t yoe,
                             int64_t capacity, Profile *out);
void dom_build_request(const char *rid, const char *mentor, const char *mentee,
                       Request *out);
int64_t dom_profile_score(const Profile *profile, int64_t accepted, int64_t declined);
void dom_profile_row(const Profile *profile, int64_t accepted, int64_t declined,
                     char *out, size_t cap);

void reg_init(Registry *registry);
Profile *reg_find_user(Registry *registry, const char *uid);
StatusCode reg_add_user(Registry *registry, const Profile *profile);
StatusCode reg_replace_user(Registry *registry, const Profile *profile);
int reg_remove_user(Registry *registry, const char *uid);
Request *reg_find_request(Registry *registry, const char *rid);
StatusCode reg_add_request(Registry *registry, const Request *request);
Request *reg_pair_request(Registry *registry, const char *mentor, const char *mentee);
int64_t reg_status_count(const Registry *registry, const char *status);
int64_t reg_accepted_for(const Registry *registry, const char *uid);
int64_t reg_declined_for(const Registry *registry, const char *uid);
void reg_next_request_id(const Registry *registry, char *out, size_t cap);
StatusCode reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snap);
void snap_free(Snapshot *snap);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Snapshot *snapshot, const char *label);
int jrn_size(const Journal *journal);
bool jrn_can_rewind(const Journal *journal, int64_t steps);
StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out);
void jrn_free(Journal *journal);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_update(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_mentor(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);

void srch_run(const Registry *registry, const ParsedLine *line, OutputBlock *out);
int64_t met_mean_bp(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
int64_t met_percentile90(int64_t *values, int count);
void met_search_summary(int64_t matched, int64_t returned, const int64_t *scores,
                        int score_count, const int64_t *yoe, int yoe_count,
                        char *out, size_t cap);
void met_render_report(const Registry *registry, OutputBlock *out);

#endif
