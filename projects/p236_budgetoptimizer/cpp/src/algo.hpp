#ifndef BUDGET_ALGO_HPP
#define BUDGET_ALGO_HPP

#include <map>
#include <string>
#include <vector>

// Shared entry record: every row of the ledger window.
struct Entry {
    std::string id;
    std::string kind;
    std::string cat;
    long long cents;
};

// Result of the greedy cut planner; `chosen` empty means impossible.
struct CutPlan {
    std::vector<Entry> chosen;
    long long acc;
    bool possible;
};

// Fixed two-decimal formatting shared by ratios and averages.
std::string fmt2(double value);
// Percent of `part` over `whole` with half-away-from-zero rounding.
std::string pct(long long part, long long whole);

// Expense rows sorted by value descending, then identifier ascending.
std::vector<Entry> rankExpenses(const std::vector<Entry> &entries);
// Greedy largest-first selection whose running total reaches `target`.
CutPlan greedyCut(const std::vector<Entry> &entries, long long target);
// Sum cents per key (category name for expenses, aggregate label otherwise).
std::map<std::string, long long> aggregate(const std::vector<Entry> &entries, bool byCategory);
// Top-n categories ordered by spent desc then name asc.
std::vector<std::pair<std::string, long long>> topCategories(const std::map<std::string, long long> &totals, int n);
// Min, max and mean of raw cents over all rows (zeros when empty).
void balanceStats(const std::vector<Entry> &entries, long long &mn, long long &mx, double &avg);
// Binary search over sorted identifiers, -1 when absent.
int binaryLookup(const std::vector<std::string> &sortedIds, const std::string &target);

#endif
