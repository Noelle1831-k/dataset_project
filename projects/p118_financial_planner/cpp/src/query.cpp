#include "app.hpp"
using namespace std;

namespace planner {
string queryTxns(const State &state, const vector<string> &args) {
    if (args.size() != 6) {
        return "ERR SYNTAX";
    }
    if (args[0] != "IN" && args[0] != "EX" && args[0] != "ALL") {
        return "ERR ARG";
    }
    if (args[1] != "ALL" && !validCategory(args[1])) {
        return "ERR ARG";
    }
    long long low = 0;
    long long high = 0;
    long long firstValue = 0;
    long long lastValue = 0;
    if (!parseLong(args[2], 0, MAX_AMOUNT, low) ||
        !parseLong(args[3], 0, MAX_AMOUNT, high) ||
        !parseLong(args[4], 1, MAX_DAY, firstValue) ||
        !parseLong(args[5], 1, MAX_DAY, lastValue)) {
        return "ERR ARG";
    }
    if (low > high || firstValue > lastValue) {
        return "ERR ARG";
    }
    int firstDay = static_cast<int>(firstValue);
    int lastDay = static_cast<int>(lastValue);
    vector<const Txn *> rows;
    for (size_t i = 0; i < state.txns.size(); i++) {
        const Txn &row = state.txns[i];
        if (args[0] != "ALL" && row.kind != args[0]) {
            continue;
        }
        if (args[1] != "ALL" && row.cat != args[1]) {
            continue;
        }
        if (row.amount < low || row.amount > high) {
            continue;
        }
        if (row.day < firstDay || row.day > lastDay) {
            continue;
        }
        rows.push_back(&row);
    }
    sort(rows.begin(), rows.end(), [](const Txn *left, const Txn *right) {
        if (left->day != right->day) {
            return left->day < right->day;
        }
        if (left->amount != right->amount) {
            return left->amount > right->amount;
        }
        return left->id < right->id;
    });
    long long total = 0;
    ostringstream out;
    out << "RESULT " << rows.size();
    for (size_t i = 0; i < rows.size(); i++) {
        const Txn *row = rows[i];
        total += row->kind == "IN" ? row->amount : -row->amount;
        out << "\nTXN " << row->id << " " << row->kind << " " << row->cat
            << " " << row->amount << " " << row->day;
    }
    out << "\nTOTAL " << total;
    return out.str();
}
}
