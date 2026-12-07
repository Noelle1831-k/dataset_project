#ifndef PARTY_QUEST_COMMON_H
#define PARTY_QUEST_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_MEMBERS 24
#define MAX_QUESTS 256
#define MAX_TEAM 3
#define MAX_SNAPSHOTS 80
#define MAX_ARGS 8
#define MAX_OP_LINES 8
#define MAX_TEXT_LINES 300
#define LINE_CAP 192
#define ID_CAP 17
#define NAME_CAP 25
#define PARTY_CAP 25
#define ROLE_CAP 10
#define STATUS_CAP 8
#define NOTE_CAP 80
#define TOKEN_CAP 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    LEX_OK = 0,
    LEX_EMPTY,
    LEX_SYNTAX
} LexStatus;

typedef struct {
    char key[16];
    char value[TOKEN_CAP];
} LexArg;

typedef struct {
    char cmd[24];
    LexArg args[MAX_ARGS];
    int nargs;
    char error[16];
} LexResult;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    char role[ROLE_CAP];
    int slot;
    int64_t points;
    int64_t completed;
} Member;

typedef struct {
    char id[ID_CAP];
    char title[NAME_CAP];
    int difficulty;
    int64_t reward;
    int64_t required;
    int64_t progress;
    char status[STATUS_CAP];
    char team[MAX_TEAM][ID_CAP];
    int team_count;
} Quest;

typedef struct {
    bool initialized;
    char party[PARTY_CAP];
    int capacity;
    int64_t tick;
    int next_slot;
    Member members[MAX_MEMBERS];
    int member_count;
    Quest quests[MAX_QUESTS];
    int quest_count;
} State;

typedef struct {
    int seq;
    int64_t tick;
    char command[24];
    char note[NOTE_CAP];
} JournalEntry;

typedef struct {
    State snapshots[MAX_SNAPSHOTS];
    JournalEntry entries[MAX_SNAPSHOTS];
    int snapshot_count;
    int entry_count;
    int seq;
} JournalLog;

typedef struct {
    State state;
    JournalLog journal;
} Engine;

typedef struct {
    bool ok;
    char code[24];
    char lines[MAX_OP_LINES][LINE_CAP];
    int line_count;
} OpResult;

typedef struct {
    int64_t tank;
    int64_t healer;
    int64_t dps;
    int64_t support;
} RoleCounts;

typedef struct {
    int64_t open;
    int64_t active;
    int64_t done;
} StatusCounts;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    char role[ROLE_CAP];
    int slot;
    int64_t points;
    int64_t completed;
    int64_t active;
} MemberRow;

typedef struct {
    char id[ID_CAP];
    char title[NAME_CAP];
    char status[STATUS_CAP];
    int difficulty;
    int64_t reward;
    int64_t required;
    int64_t progress;
    int64_t pct;
    char team[MAX_TEAM][ID_CAP];
    int team_count;
    int rank;
} QuestRow;

typedef struct {
    char lines[MAX_TEXT_LINES][LINE_CAP];
    int count;
} TextBlock;

LexStatus lex_split(const char *line, LexResult *out);
const char *lex_arg(const LexResult *result, const char *key);
bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *value);
bool lex_token(const char *raw, size_t max_len, char *out, size_t out_cap);
bool lex_role(const char *raw, char *out, size_t out_cap);
bool lex_enum(const char *raw, const char *const *allowed, int count,
              char *out, size_t out_cap);
bool lex_exact(const LexResult *result, const char *const *required, int count);
bool lex_optional(const LexResult *result, const char *const *required, int required_count,
                  const char *const *optional, int optional_count);

void dom_reset(State *state);
bool dom_add_member(State *state, const char *id, const char *name,
                    const char *role, int slot);
bool dom_add_quest(State *state, const char *id, const char *title,
                   int difficulty, int64_t reward);
int64_t dom_quest_pct(const Quest *quest);
int dom_status_rank(const char *status);

Member *reg_member(State *state, const char *id);
Quest *reg_quest(State *state, const char *id);
RoleCounts reg_role_counts(const State *state);
int64_t reg_member_active(const State *state, const char *member_id);
StatusCounts reg_status_counts(const State *state);
int reg_member_rows(const State *state, MemberRow *rows);
int reg_quest_rows(const State *state, QuestRow *rows);

void jrn_reset(JournalLog *log, const State *state);
void jrn_record(JournalLog *log, const State *state, const char *command,
                const char *note);
int jrn_depth(const JournalLog *log);
int jrn_size(const JournalLog *log);
bool jrn_rollback(JournalLog *log, int steps, State *restored, char *error);
int jrn_history(const JournalLog *log, int limit, JournalEntry *rows);

void ops_result_ok(OpResult *out);
void ops_result_error(OpResult *out, const char *code);
void ops_add_line(OpResult *out, const char *line);
void ops_init(Engine *engine);
void ops_init_party(Engine *engine, const char *party, int capacity, OpResult *out);
void ops_register_member(Engine *engine, const char *id, const char *name,
                         const char *role, OpResult *out);
void ops_create_quest(Engine *engine, const char *id, const char *title,
                      int difficulty, int64_t reward, OpResult *out);
void ops_assign_member(Engine *engine, const char *quest_id,
                       const char *member_id, OpResult *out);
void ops_advance_quest(Engine *engine, const char *quest_id, int64_t points,
                       OpResult *out);
void ops_rollback(Engine *engine, int steps, OpResult *out);

int srch_filter_quests(const QuestRow *input, int count, const State *state,
                       const char *status, const char *role, int min_difficulty,
                       QuestRow *output);
int srch_filter_members(const MemberRow *input, int count, const char *role,
                        int64_t min_points, MemberRow *output);
void srch_sort_quests(QuestRow *rows, int count, const char *mode);
void srch_sort_members(MemberRow *rows, int count, const char *mode);
int srch_bound(int count, int limit);

void met_add(TextBlock *block, const char *line);
void met_summary(const Engine *engine, TextBlock *block);
void met_quests(const QuestRow *rows, int count, TextBlock *block);
void met_members(const MemberRow *rows, int count, TextBlock *block);
void met_quest_detail(const QuestRow *row, TextBlock *block);
void met_history(const JournalEntry *rows, int count, TextBlock *block);

#endif
