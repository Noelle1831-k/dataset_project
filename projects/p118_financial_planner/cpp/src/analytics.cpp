#include "app.hpp"
using namespace std;

namespace planner {
string buildReport(const State &state) {
    long long income = 0;
    long long expense = 0;
    int expenseCount = 0;
    for (size_t i = 0; i < state.txns.size(); i++) {
        const Txn &row = state.txns[i];
        if (row.kind == "IN") {
            income += row.amount;
        } else {
            expense += row.amount;
            expenseCount++;
        }
    }
    long long average = expenseCount > 0 ? expense / expenseCount : 0;
    ostringstream out;
    out << "REPORT TXNS=" << state.txns.size() << " INCOME=" << income
        << " EXPENSE=" << expense << " NET=" << income - expense
        << " AVG_EXP=" << average;
    map<string, long long> spends = spentByCategory(state);
    vector<const Budget *> budgets;
    for (size_t i = 0; i < state.budgets.size(); i++) {
        budgets.push_back(&state.budgets[i]);
    }
    sort(budgets.begin(), budgets.end(), [](const Budget *left, const Budget *right) {
        return left->cat < right->cat;
    });
    long long totalLimit = 0;
    int overCount = 0;
    for (size_t i = 0; i < budgets.size(); i++) {
        totalLimit += budgets[i]->limit;
        long long spent = spends[budgets[i]->cat];
        if (budgetStatus(spent, budgets[i]->limit) == "OVER") {
            overCount++;
        }
    }
    out << "\nBUDGETS " << budgets.size() << " " << totalLimit << " " << overCount;
    vector<pair<string, long long> > top = topCategories(state, 3);
    for (size_t i = 0; i < top.size(); i++) {
        const string &category = top[i].first;
        long long spent = top[i].second;
        const Budget *found = findBudget(state, category);
        long long limit = found == nullptr ? 0 : found->limit;
        out << "\nTOP " << i + 1 << " " << category << " " << spent << " "
            << limit << " " << basisPoints(spent, limit) << " "
            << budgetStatus(spent, limit);
    }
    for (size_t i = 0; i < budgets.size(); i++) {
        const Budget *budget = budgets[i];
        long long spent = spends[budget->cat];
        out << "\nBUDGET " << budget->cat << " " << budget->limit << " "
            << spent << " " << basisPoints(spent, budget->limit) << " "
            << budgetStatus(spent, budget->limit);
    }
    return out.str();
}
}
