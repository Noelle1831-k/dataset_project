#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <algorithm>
#include <string>
#include <vector>

struct Structure {
    std::string sid;
    std::string kind;
    long long goldCost;
    long long woodCost;
    long long stoneCost;
    long long income;
    long long buildTurn;
};

struct State {
    bool initialized;
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long army;
    long long wins;
    long long territories;
    std::vector<Structure> structures;
};

struct Frame {
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long army;
    long long wins;
    long long territories;
    std::vector<Structure> rows;
};

class History {
public:
    History();
    void clear();
    std::size_t depth() const;
    void push(const State &state);
    bool undo(State &state);

private:
    std::vector<Frame> frames_;
};

struct RankRow {
    long long points;
    std::string sid;
    std::string kind;
};

struct Filter {
    std::string kind;
    long long floor;
    std::string code;
};

bool isBlank(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
std::string parseIntCode(const std::string &text, long long lo, long long hi, long long &value);
bool validId(const std::string &text);
bool validKind(const std::string &text);

void resetState(State &state, long long gold, long long food, long long wood, long long stone);
long long structureCount(const State &state);
long long totalCost(const Structure &structure);
bool hasStructure(const State &state, const std::string &sid);
Structure *findStructure(State &state, const std::string &sid);
bool insertStructure(State &state, const Structure &structure);
bool atCapacity(const State &state);
long long prestige(const State &state);
std::vector<std::string> orderedIds(const State &state);

std::string doInit(State &state, const std::vector<std::string> &args);
std::string doBuild(State &state, const std::vector<std::string> &args);
std::string doRecruit(State &state, const std::vector<std::string> &args);
std::string doRaid(State &state, const std::vector<std::string> &args);
std::string doTick(State &state, const std::vector<std::string> &args);
void applyIncome(State &state, const Structure &structure);

Frame captureState(const State &state);
void restoreState(State &state, const Frame &frame);

std::vector<Structure> selectStructures(State &state, const std::string &kind,
                                        long long minIncome);
long long incomeTotal(const State &state, const std::string &kind);
std::string buildRow(const Structure &structure, long long turn);
Filter parseFilter(const std::vector<std::string> &args);

long long structureScore(const Structure &structure, long long turn);
std::vector<RankRow> rankStructures(const State &state, long long limit);
std::string renderRanking(const State &state, long long limit);
long long topIncome(const State &state);

long long medianIncome(const std::vector<long long> &incomes);
std::vector<long long> collectIncomes(const State &state);
std::string summarizeState(const State &state);

#endif
