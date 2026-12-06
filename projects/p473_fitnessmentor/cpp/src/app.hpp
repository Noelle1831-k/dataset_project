#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int MAX_EXERCISES = 256;
const int MAX_MEMBERS = 128;
const int MAX_SESSIONS = 4096;
const int MAX_UNDO = 256;
const int PLAN_LIMIT = 8;
const int ID_LIMIT = 24;
const int NAME_LIMIT = 31;

struct Exercise {
    std::string id;
    std::string name;
    std::string muscle;
    std::string equip;
    int minutes = 0;
    int intensity = 0;
    int seq = 0;
};

struct Member {
    std::string id;
    std::string name;
    std::string goal;
    int level = 0;
    unsigned equipMask = 0;
    int budget = 0;
    bool hasBudget = false;
    int seq = 0;
};

struct Session {
    std::string member;
    std::string exercise;
    int minutes = 0;
    int rpe = 0;
    int index = 0;
};

struct UndoEntry {
    std::string kind;
    Exercise exercise;
    Member member;
    Session session;
    int oldBudget = 0;
    bool oldHasBudget = false;
};

struct Store {
    std::map<std::string, Exercise> exercises;
    std::map<std::string, Member> members;
    std::vector<Session> sessions;
    std::vector<UndoEntry> undo;
    int sequence = 0;
};

extern const char *MUSCLES[5];
extern const char *EQUIPS[4];
extern const char *GOALS[4];

std::vector<std::string> Tokenize(const std::string &line);
bool IsToken(const std::string &value, int limit);
bool ParseInt(const std::string &token, int *out);
int ParseChoice(const std::string &token, const char *const *choices, int count);
bool InRange(int value, int low, int high);
bool ParseEquipList(const std::string &token, unsigned *mask);

void InitStore(Store &st);
Exercise MakeExercise(Store &st, const std::string &id, const std::string &name,
                      const std::string &muscle, const std::string &equip,
                      int minutes, int intensity);
Member MakeMember(Store &st, const std::string &id, const std::string &name,
                  const std::string &goal, int level, unsigned equipMask);
Exercise *FindExercise(Store &st, const std::string &id);
Member *FindMember(Store &st, const std::string &id);
int CountReferences(const Store &st, const std::string &exId);
std::vector<Session> SessionsFor(const Store &st, const std::string &memberId);
int ExerciseCount(const Store &st);
int MemberCount(const Store &st);

void PushUndoExercise(Store &st, const std::string &kind, const Exercise &ex);
void PushUndoMember(Store &st, const std::string &kind, const Member &member,
                    int oldBudget, bool oldHasBudget);
void PushUndoSession(Store &st, const std::string &kind, const Session &session);
bool HasUndo(const Store &st);
std::string UndoLast(Store &st);

bool Compatible(const Member &member, const Exercise &exercise);
std::vector<Exercise> CollectEligible(const Store &st, const Member &member);
std::string MuscleOf(const Store &st, const std::string &exId);
int DistinctExercises(const std::vector<Session> &sessions);

int Score(const Exercise &exercise, const Member &member);
std::vector<Exercise> BuildPlan(const Store &st, const Member &member);
std::vector<std::string> CmdPlan(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> CmdRank(Store &st, const std::vector<std::string> &toks);

std::vector<std::string> CmdAdd(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> CmdDel(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> CmdUser(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> CmdAvail(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> CmdLog(Store &st, const std::vector<std::string> &toks);

std::vector<std::string> MemberReport(const Store &st, const Member &member);
std::vector<std::string> GlobalReport(const Store &st);
std::vector<std::string> CmdStats(Store &st, const std::vector<std::string> &toks);

#endif
