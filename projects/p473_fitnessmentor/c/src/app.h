#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_LIMIT 24
#define NAME_LIMIT 31
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define MAX_EXERCISES 256
#define MAX_MEMBERS 128
#define MAX_SESSIONS 4096
#define MAX_UNDO 256
#define PLAN_LIMIT 8

enum {
    UNDO_ADD = 0,
    UNDO_DEL = 1,
    UNDO_USER = 2,
    UNDO_AVAIL = 3,
    UNDO_LOG = 4
};

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    int muscle;
    int equip;
    int minutes;
    int intensity;
    int seq;
} Exercise;

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    int goal;
    int level;
    unsigned equip_mask;
    int budget;
    int has_budget;
    int seq;
} Member;

typedef struct {
    char member[ID_LIMIT + 1];
    char exercise[ID_LIMIT + 1];
    int minutes;
    int rpe;
    int index;
} Session;

typedef struct {
    int kind;
    Exercise exercise;
    Member member;
    Session session;
    int old_budget;
    int old_has_budget;
} UndoEntry;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    Member members[MAX_MEMBERS];
    int member_count;
    Session sessions[MAX_SESSIONS];
    int session_count;
    UndoEntry undo[MAX_UNDO];
    int undo_count;
    int sequence;
} Store;

typedef struct {
    int count;
    char item[MAX_TOKENS][TOKEN_LEN];
} Tokens;

extern const char *MUSCLES[5];
extern const char *EQUIPS[4];
extern const char *GOALS[4];

void CopyStr(char *dst, size_t cap, const char *src);
int Tokenize(const char *line, Tokens *out);
int IsToken(const char *value, int limit);
int ParseInt(const char *token, int *out);
int ParseChoice(const char *token, const char *const *choices, int count);
int InRange(int value, int low, int high);
int ParseEquipList(const char *token, unsigned *mask);

void InitStore(Store *st);
Exercise MakeExercise(Store *st, const char *id, const char *name, int muscle,
                      int equip, int minutes, int intensity);
Member MakeMember(Store *st, const char *id, const char *name, int goal,
                  int level, unsigned equip_mask);
Exercise *FindExercise(Store *st, const char *id);
Member *FindMember(Store *st, const char *id);
int CountReferences(const Store *st, const char *ex_id);
int ExerciseCount(const Store *st);
int MemberCount(const Store *st);

int Compatible(const Member *member, const Exercise *exercise);
int CollectEligible(const Store *st, const Member *member, const Exercise **out, int cap);
int MuscleOf(const Store *st, const char *ex_id);
int DistinctExercises(const Store *st, const char *member_id);

int Score(const Exercise *exercise, const Member *member);
int BuildPlan(const Store *st, const Member *member, const Exercise **chosen, int cap);
void CmdPlan(Store *st, Tokens *toks);
void CmdRank(Store *st, Tokens *toks);

void PushUndoExercise(Store *st, int kind, const Exercise *ex);
void PushUndoMember(Store *st, int kind, const Member *member, int old_budget, int old_has_budget);
void PushUndoSession(Store *st, int kind, const Session *session);
int HasUndo(const Store *st);
int UndoLast(Store *st);

void CmdAdd(Store *st, Tokens *toks);
void CmdDel(Store *st, Tokens *toks);
void CmdUser(Store *st, Tokens *toks);
void CmdAvail(Store *st, Tokens *toks);
void CmdLog(Store *st, Tokens *toks);

void MemberReport(const Store *st, const Member *member);
void GlobalReport(const Store *st);
void CmdStats(Store *st, Tokens *toks);

#endif
