#ifndef QUEST_COMPANION_APP_HPP
#define QUEST_COMPANION_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace qc {
const int MAX_ID = 999999;
const int MAX_TITLE = 64;
const int MAX_CATEGORY = 32;
const int MAX_DESC = 80;
const int MAX_QUESTS = 100;
const int MAX_OBJECTIVES = 12;
const int MAX_HISTORY = 4096;

struct Objective {
    int weight;
    bool done;
    std::string desc;
};

struct Quest {
    int id;
    std::string title;
    std::string category;
    int difficulty;
    int reward;
    std::vector<Objective> objectives;
};

struct Action {
    std::string kind;
    int id;
    int index;
};

struct State {
    std::vector<Quest> quests;
    std::vector<Action> history;
};

struct Stats {
    int quests;
    int open;
    int done;
    int objectives;
    int doneObjectives;
    int rewardTotal;
    int progressAverage;
    int categories;
};

State newState();
void resetState(State &state);
Quest *findQuest(State &state, int questId);
void addQuest(State &state, Quest quest);
bool removeQuest(State &state, int questId);
void addObjective(Quest &quest, int weight, const std::string &desc);
bool removeObjective(Quest &quest);
Objective *findObjective(Quest &quest, int index);
int progressBp(const Quest &quest);
std::string questStatus(const Quest &quest);
void objectiveCounts(const Quest &quest, int &done, int &total);
std::vector<Quest *> allQuests(State &state);
std::vector<Quest *> orderedQuests(State &state);

std::vector<std::string> tokenizeLine(const std::string &line);
bool parseIntToken(const std::string &token, int low, int high, int &out);
bool validText(const std::string &token, int limit);
std::string commandOf(const std::vector<std::string> &tokens);
bool countIs(const std::vector<std::string> &tokens, std::size_t expected);
std::string errorLine(const std::string &code);

void recordAction(State &state, const std::string &kind, int questId, int index = 0);
bool undoAction(State &state, Action &entry);

std::string createQuest(State &state, int questId, const std::string &title,
                        const std::string &category, int difficulty, int reward);
std::string attachObjective(State &state, int questId, int weight, const std::string &desc);
std::string completeObjective(State &state, int questId, int index);
void mutationResult(State &state, int questId, int &progress, std::string &status);

std::string questLine(const Quest &quest);
std::vector<Quest *> selectQuests(State &state, const std::string &mode,
                                  const std::string &category);
std::vector<std::string> queryList(State &state, const std::string &mode,
                                   const std::string &category = "");
bool detailLines(State &state, int questId, std::vector<std::string> &lines);
std::vector<std::string> categoryNames(State &state);

std::vector<std::string> rankLines(State &state, int limit);

Stats aggregate(State &state);
std::string statsLine(State &state);
}

#endif
