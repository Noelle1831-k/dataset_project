#include "app.hpp"

#include <algorithm>

using namespace std;

vector<string> reportList(State &state, const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR ARGS"};
    }
    bool filtered = false;
    string category;
    if (args.size() == 1) {
        if (!validCategory(args[0])) {
            return {"ERR ARG"};
        }
        filtered = true;
        category = args[0];
    }
    vector<Expense> items;
    for (const pair<const int, Expense> &entry : state.expenses) {
        if (filtered && entry.second.category != category) {
            continue;
        }
        items.push_back(entry.second);
    }
    sort(items.begin(), items.end(), [](const Expense &a, const Expense &b) {
        if (a.day != b.day) {
            return a.day < b.day;
        }
        return a.eid < b.eid;
    });
    vector<string> lines;
    long long total = 0;
    for (const Expense &expense : items) {
        lines.push_back("E " + to_string(expense.eid) + " " + expense.category + " "
                        + to_string(expense.amount) + " " + to_string(expense.day));
        total += expense.amount;
    }
    lines.push_back("TOTAL " + to_string(items.size()) + " " + to_string(total));
    return lines;
}
