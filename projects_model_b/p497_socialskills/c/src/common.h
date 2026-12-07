#ifndef SOCIALSKILLS_COMMON_H
#define SOCIALSKILLS_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_CAP 64
#define TOKEN_MAX 8
#define INPUT_MAX 512
#define OUT_LINE_MAX 256
#define RESULT_MAX 128

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_LIMIT, ST_DOMAIN } StatusCode;

typedef struct {
    char id[33];
    char name[33];
    char track[16];
    int64_t skills[4];
    int64_t goals[4];
    int64_t sessions;
} Member;

typedef struct {
    Member items[REG_CAP];
    int count;
} Registry;

typedef struct {
    Member items[REG_CAP];
    int count;
} Frame;

typedef struct {
    Frame *frames;
    int length;
    int limit;
} Journal;

typedef struct {
    int count;
    bool stop;
    char lines[RESULT_MAX][LINE_MAX];
} Result;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

int lex_split(char *line, char *tokens[], int max_tokens);
void lex_command(char *const tokens[], int count, char out[16]);
bool lex_expected(int count, int wanted);
bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *value);
bool lex_parse_word(const char *token);
bool lex_parse_skill(const char *token, char out[16]);
bool lex_parse_track(const char *token, char out[16]);
bool dom_build(const char *id, const char *name, const char *track, Member *member);
int dom_skill_index(const char *skill);
int64_t dom_total(const Member *member);
bool dom_practice_allowed(const Member *member, int index, int64_t points);
bool dom_goal_achieved(const Member *member, int index);
void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Member *member);
void reg_snapshot(const Registry *registry, Frame *frame);
void reg_restore(Registry *registry, const Frame *frame);
int reg_size(const Registry *registry);
void reg_totals(const Registry *registry, int64_t *sessions, int64_t *points);
void jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int64_t requested, int64_t *depth);
void res_push(Result *result, const char *line);
void met_report_lines(const Member *member, Result *result);
void srch_format_filter(const char *skill, const Registry *registry, int64_t low, int64_t high, Result *result);
void srch_format_leaderboard(const char *skill, const Registry *registry, int64_t limit, Result *result);
void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
Result ops_execute(OperationEngine *engine, char *tokens[], int count);
#endif
