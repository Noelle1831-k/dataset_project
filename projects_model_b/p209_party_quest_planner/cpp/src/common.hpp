#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Lexed {
    std::string cmd;
    std::map<std::string, std::string> args;
    std::string error;
};

struct Decoded {
    i64 value = 0;
    std::string text;
    std::string error;
};

struct Member {
    std::string memberId;
    std::string name;
    std::string role;
    int slot = 0;
    i64 points = 0;
    i64 completed = 0;
};

struct Quest {
    std::string questId;
    std::string title;
    int difficulty = 1;
    i64 reward = 0;
    i64 required = 0;
    i64 progress = 0;
    std::string status = "open";
    std::vector<std::string> team;
};

struct State {
    bool initialized = false;
    std::string party;
    int capacity = 0;
    i64 tick = 0;
    int nextSlot = 1;
    std::unordered_map<std::string, Member> members;
    std::unordered_map<std::string, Quest> quests;
};

struct JournalEntry {
    int seq = 0;
    i64 tick = 0;
    std::string command;
    std::string note;
};

struct OpResult {
    bool ok = false;
    std::string code;
    std::vector<std::string> lines;
};

struct RoleCounts {
    i64 tank = 0;
    i64 healer = 0;
    i64 dps = 0;
    i64 support = 0;
};

struct StatusCounts {
    i64 open = 0;
    i64 active = 0;
    i64 done = 0;
};

struct MemberRow {
    std::string id;
    std::string name;
    std::string role;
    int slot = 0;
    i64 points = 0;
    i64 completed = 0;
    i64 active = 0;
};

struct QuestRow {
    std::string id;
    std::string title;
    std::string status;
    int difficulty = 1;
    i64 reward = 0;
    i64 required = 0;
    i64 progress = 0;
    i64 pct = 0;
    std::vector<std::string> team;
    int rank = 99;
};

struct RollbackResult {
    bool ok = false;
    State state;
    i64 tick = 0;
    std::string error;
};

std::string trimCopy(const std::string &value);
std::string lowerAscii(const std::string &value);
Lexed splitCommand(const std::string &line);
Decoded decodeInt(const std::string &raw, i64 low, i64 high);
Decoded decodeToken(const std::string &raw, std::size_t maxLen);
Decoded decodeRole(const std::string &raw);
std::string exactKeys(const std::map<std::string, std::string> &args,
                      const std::vector<std::string> &required);
std::string optionalKeys(const std::map<std::string, std::string> &args,
                         const std::vector<std::string> &required,
                         const std::vector<std::string> &optional);

State createState();
State cloneState(const State &source);
Member buildMember(const std::string &memberId, const std::string &name,
                   const std::string &role, int slot);
Quest buildQuest(const std::string &questId, const std::string &title,
                 int difficulty, i64 reward);
i64 questPct(const Quest &quest);
int statusRank(const std::string &status);

class Repository {
public:
    explicit Repository(State *state);
    void bind(State *state);
    Member *member(const std::string &memberId);
    Quest *quest(const std::string &questId);
    void addMember(const Member &item);
    void addQuest(const Quest &item);
    RoleCounts roleCounts() const;
    i64 memberActive(const std::string &memberId) const;
    StatusCounts statusCounts() const;
    std::vector<MemberRow> memberRows() const;
    std::vector<QuestRow> questRows() const;

private:
    State *state_;
};

class JournalLog {
public:
    void reset(const State &state);
    void record(const State &state, const std::string &command,
                const std::string &note);
    int depth() const;
    int size() const;
    RollbackResult rollback(int steps);
    std::vector<JournalEntry> historyRows(int limit) const;

private:
    std::vector<State> snapshots_;
    std::vector<JournalEntry> entries_;
    int seq_ = 0;
};

class Engine {
public:
    Engine();
    OpResult initParty(const std::string &party, int capacity);
    OpResult registerMember(const std::string &memberId, const std::string &name,
                            const std::string &role);
    OpResult createQuest(const std::string &questId, const std::string &title,
                         int difficulty, i64 reward);
    OpResult assignMember(const std::string &questId, const std::string &memberId);
    OpResult advanceQuest(const std::string &questId, i64 points);
    OpResult rollback(int steps);

    State state;
    Repository repo;
    JournalLog journal;

private:
    void commit(const std::string &command, const std::string &note);
};

std::vector<QuestRow> filterQuests(const std::vector<QuestRow> &rows,
                                   const std::unordered_map<std::string, std::string> &roleMap,
                                   const std::string &status, const std::string &role,
                                   int minDifficulty);
std::vector<MemberRow> filterMembers(const std::vector<MemberRow> &rows,
                                     const std::string &role, i64 minPoints);
std::vector<QuestRow> sortQuests(const std::vector<QuestRow> &rows,
                                 const std::string &mode);
std::vector<MemberRow> sortMembers(const std::vector<MemberRow> &rows,
                                   const std::string &mode);
std::vector<QuestRow> boundedQuests(const std::vector<QuestRow> &rows, int limit);
std::vector<MemberRow> boundedMembers(const std::vector<MemberRow> &rows, int limit);

std::vector<std::string> summaryLines(const Engine &engine);
std::string teamText(const std::vector<std::string> &team);
std::vector<std::string> questLines(const std::vector<QuestRow> &rows,
                                    const std::string &title = "QUESTS");
std::vector<std::string> memberLines(const std::vector<MemberRow> &rows);
std::vector<std::string> questDetailLines(const QuestRow &row);
std::vector<std::string> historyLines(const std::vector<JournalEntry> &rows);

}  // namespace engine
