#include "app.hpp"

using namespace std;

string tipLine(const Row &row);

static vector<string> handleAdd(Store &st, vector<Action> &stack, const vector<string> &toks) {
    vector<string> out;
    if (toks.size() != 5) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int id = 0;
    long long amount = 0;
    int day = 0;
    if (!parseId(toks[1], id) || !parseAmount(toks[3], amount) || !parseDay(toks[4], day)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    if (!validCategory(toks[2])) {
        out.push_back("ERR BAD_CAT");
        return out;
    }
    out.push_back(addExpense(st, id, toks[2], amount, day, stack));
    return out;
}

static vector<string> handleUpdate(Store &st, vector<Action> &stack, const vector<string> &toks) {
    vector<string> out;
    if (toks.size() != 4) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int id = 0;
    long long amount = 0;
    int day = 0;
    if (!parseId(toks[1], id) || !parseAmount(toks[2], amount) || !parseDay(toks[3], day)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    out.push_back(updateExpense(st, id, amount, day, stack));
    return out;
}

static vector<string> handleDel(Store &st, vector<Action> &stack, const vector<string> &toks) {
    vector<string> out;
    if (toks.size() != 2) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int id = 0;
    if (!parseId(toks[1], id)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    out.push_back(delExpense(st, id, stack));
    return out;
}

static vector<string> handleBudget(Store &st, vector<Action> &stack, const vector<string> &toks) {
    vector<string> out;
    if (toks.size() != 3) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    if (!validCategory(toks[1])) {
        out.push_back("ERR BAD_CAT");
        return out;
    }
    long long cents = 0;
    if (!parseBudget(toks[2], cents)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    out.push_back(setCategoryBudget(st, toks[1], cents, stack));
    return out;
}

static vector<string> handleList(Store &st) {
    vector<string> out;
    vector<Item> items = allItems(st);
    for (size_t i = 0; i < items.size(); i++) {
        stringstream ss;
        ss << "ITEM " << items[i].id << " " << items[i].category << " "
           << items[i].amount << " " << items[i].day;
        out.push_back(ss.str());
    }
    stringstream tail;
    tail << "TOTAL " << items.size() << " " << totalAmount(st);
    out.push_back(tail.str());
    return out;
}

static vector<string> handleRank(Store &st, const vector<string> &toks) {
    vector<string> out;
    if (toks.size() != 2) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int k = 0;
    if (!parseRankK(toks[1], k)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    vector<Row> rows = categoryRank(st, k);
    for (size_t i = 0; i < rows.size(); i++) {
        stringstream ss;
        ss << "RANK " << rows[i].name << " " << rows[i].spend << " "
           << rows[i].budget << " " << rows[i].delta;
        out.push_back(ss.str());
    }
    return out;
}

static vector<string> handleReport(Store &st) {
    vector<string> out;
    vector<Row> rows = categoryRows(st);
    sortRows(rows);
    long long total = totalAmount(st);
    Header h = buildReport(rows, total);
    out.push_back(formatHeader(h));
    for (size_t i = 0; i < rows.size(); i++) {
        out.push_back(formatCat(rows[i], total));
    }
    for (size_t i = 0; i < rows.size(); i++) {
        out.push_back(tipLine(rows[i]));
    }
    return out;
}

vector<string> dispatch(Store &st, vector<Action> &stack, const string &line) {
    vector<string> toks = tokenize(line);
    if (toks.empty()) {
        return vector<string>();
    }
    string cmd = toks[0];
    for (size_t i = 0; i < cmd.size(); i++) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 'a' + 'A');
        }
    }
    if (cmd == "ADD") {
        return handleAdd(st, stack, toks);
    }
    if (cmd == "UPDATE") {
        return handleUpdate(st, stack, toks);
    }
    if (cmd == "DEL") {
        return handleDel(st, stack, toks);
    }
    if (cmd == "BUDGET") {
        return handleBudget(st, stack, toks);
    }
    if (cmd == "UNDO") {
        int count = undoLast(stack, st);
        stringstream ss;
        ss << "OK UNDO " << count;
        return vector<string>(1, ss.str());
    }
    if (cmd == "LIST") {
        return handleList(st);
    }
    if (cmd == "RANK") {
        return handleRank(st, toks);
    }
    if (cmd == "REPORT") {
        return handleReport(st);
    }
    return vector<string>(1, string("ERR UNKNOWN"));
}

int runStream(istream &in) {
    Store st;
    vector<Action> stack;
    string raw;
    while (getline(in, raw)) {
        vector<string> toks = tokenize(raw);
        if (toks.empty()) {
            continue;
        }
        string cmd = toks[0];
        for (size_t i = 0; i < cmd.size(); i++) {
            if (cmd[i] >= 'a' && cmd[i] <= 'z') {
                cmd[i] = (char)(cmd[i] - 'a' + 'A');
            }
        }
        if (cmd == "QUIT" || cmd == "EOF") {
            break;
        }
        vector<string> out = dispatch(st, stack, raw);
        for (size_t i = 0; i < out.size(); i++) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

int main(void) {
    ios::sync_with_stdio(false);
    return runStream(cin);
}
