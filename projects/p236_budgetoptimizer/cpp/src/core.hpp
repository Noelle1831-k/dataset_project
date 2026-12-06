#ifndef BUDGET_CORE_HPP
#define BUDGET_CORE_HPP

#include <map>
#include <string>
#include <vector>

#include "algo.hpp"

static const long long MAX_CENTS = 1000000000000000LL;
static const int MAX_CAT = 16;

// Validators exposed for the command layer and unit-style checks.
bool isIntegerToken(const std::string &tok);
bool parseCents(const std::string &tok, long long &out);
bool validCat(const std::string &cat);
bool validId(const std::string &ident);
std::vector<std::string> tokenize(const std::string &line);

class Engine {
public:
    Engine();
    // Dispatch one trimmed, non-empty command line; returns multi-line text.
    std::string run(const std::string &line);

private:
    std::map<std::string, Entry> entries;
    std::map<std::string, long long> goals;
    // Undo ledger: op code plus identifier or category payload.
    std::vector<std::pair<std::string, Entry>> ledger;
    std::map<std::string, long long> goalPrev;
    long long calls;

    void push(const std::string &op, const Entry &payload);
    std::vector<Entry> expenses() const;
    std::vector<Entry> incomes() const;
    std::string doIncome(const std::vector<std::string> &toks);
    std::string doExpense(const std::vector<std::string> &toks);
    std::string doDel(const std::vector<std::string> &toks);
    std::string doSetGoal(const std::vector<std::string> &toks);
    std::string doList(const std::vector<std::string> &toks);
    std::string doReport();
    std::string doOptimize(const std::vector<std::string> &toks);
    std::string doSuggest(const std::vector<std::string> &toks);
    std::string doUndo();
    std::string doStats();
};

#endif
