#include "app.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using ll = long long;

static void emitError(const string &code) {
    cout << "ERR " << code << "\n";
}

static string runAdd(LedgerStore &store, ActionHistory &history,
                     const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return "ARGS";
    }
    Tx item{parseId(tokens[1]), parseType(tokens[2]), parseAmount(tokens[3]),
            parseCategory(tokens[4]), parseDate(tokens[5])};
    string status = addTransaction(store, history, item);
    if (status == "OK") {
        cout << "OK ADD " << item.id << "\n";
        return "";
    }
    return status;
}

static string runUpdate(LedgerStore &store, ActionHistory &history,
                        const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return "ARGS";
    }
    Tx item{parseId(tokens[1]), parseType(tokens[2]), parseAmount(tokens[3]),
            parseCategory(tokens[4]), parseDate(tokens[5])};
    string status = updateTransaction(store, history, item);
    if (status == "OK") {
        cout << "OK UPDATE " << item.id << "\n";
        return "";
    }
    return status;
}

static string runDelete(LedgerStore &store, ActionHistory &history,
                        const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ARGS";
    }
    int ident = parseId(tokens[1]);
    string status = deleteTransaction(store, history, ident);
    if (status == "OK") {
        cout << "OK DEL " << ident << "\n";
        return "";
    }
    return status;
}

static string runUndo(LedgerStore &store, ActionHistory &history,
                      const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return "ARGS";
    }
    ActionEntry entry;
    if (!applyUndo(store, history, entry)) {
        return "EMPTY_HISTORY";
    }
    cout << "OK UNDO " << entry.kind << " " << entry.id << "\n";
    return "";
}

static string runList(LedgerStore &store, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return "ARGS";
    }
    char typeFilter = parseFilterType(tokens[1]);
    string category = parseFilterCategory(tokens[2]);
    int start = parseDate(tokens[3]);
    int end = parseDate(tokens[4]);
    if (start > end) {
        return "BAD_RANGE";
    }
    vector<Tx> selected = orderedSelection(store, typeFilter, category, start, end);
    cout << "LIST " << selected.size() << "\n";
    for (const Tx &item : selected) {
        cout << item.id << " " << item.type << " " << item.amount << " "
             << item.category << " " << item.date << "\n";
    }
    return "";
}

static string runStats(LedgerStore &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return "ARGS";
    }
    Summary summary = summarize(store);
    cout << formatSummary(summary) << "\n";
    return "";
}

static string runTop(LedgerStore &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ARGS";
    }
    ll limit = parsePositive(tokens[1], "BAD_K");
    vector<CatStat> rows = topCategories(store, limit);
    cout << "TOP " << rows.size() << "\n";
    for (const CatStat &row : rows) {
        cout << row.category << " " << row.net << " " << row.income << " "
             << row.expense << " " << row.count << "\n";
    }
    return "";
}

static string dispatch(LedgerStore &store, ActionHistory &history,
                       const vector<string> &tokens) {
    try {
        string command = tokens[0];
        if (command == "ADD") {
            return runAdd(store, history, tokens);
        }
        if (command == "UPDATE") {
            return runUpdate(store, history, tokens);
        }
        if (command == "DEL") {
            return runDelete(store, history, tokens);
        }
        if (command == "UNDO") {
            return runUndo(store, history, tokens);
        }
        if (command == "LIST") {
            return runList(store, tokens);
        }
        if (command == "STATS") {
            return runStats(store, tokens);
        }
        if (command == "TOP") {
            return runTop(store, tokens);
        }
        return "UNKNOWN_CMD";
    } catch (const ParseError &error) {
        return error.code;
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    LedgerStore store;
    ActionHistory history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        istringstream stream(line);
        string word;
        while (stream >> word) {
            tokens.push_back(word);
        }
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            emitError("ARGS");
            continue;
        }
        string status = dispatch(store, history, tokens);
        if (!status.empty()) {
            emitError(status);
        }
    }
    return 0;
}
