#include "app.hpp"

using namespace std;

static bool parseCount(const string &tok, long long limit, long long *out) {
    long long value = 0;
    if (!parseSignedInt(tok, &value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    if (value > limit) {
        return false;
    }
    *out = value;
    return true;
}

static string handleDefine(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() != 5) {
        return "ERR ARG";
    }
    string name = "";
    string dim = "";
    if (!parseName(toks[1], &name) || !parseDim(toks[2], &dim)) {
        return "ERR ARG";
    }
    long long factor = 0;
    long long offset = 0;
    if (!parseSignedInt(toks[3], &factor) || !parseSignedInt(toks[4], &offset)) {
        return "ERR ARG";
    }
    string reply = defineUnit(store, name, dim, factor, offset);
    if (reply.compare(0, 3, "OK ") == 0) {
        Unit *rec = store.get(name);
        if (rec != NULL) {
            hist.recordDefine(*rec);
        }
    }
    return reply;
}

static string handleRemove(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() != 2) {
        return "ERR ARG";
    }
    string name = "";
    if (!parseName(toks[1], &name)) {
        return "ERR ARG";
    }
    if (!store.exists(name)) {
        return "ERR UNKNOWN_UNIT";
    }
    if (store.isBuiltin(name)) {
        return "ERR BUILTIN";
    }
    Unit rec = *store.get(name);
    string reply = removeUnit(store, name);
    hist.recordRemove(rec);
    return reply;
}

static string handleConvert(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() != 4) {
        return "ERR ARG";
    }
    long long value = 0;
    string src = "";
    string dst = "";
    if (!parseSignedInt(toks[1], &value) || !parseName(toks[2], &src) ||
        !parseName(toks[3], &dst)) {
        return "ERR ARG";
    }
    long long out = 0;
    string err = "";
    if (!convertValue(store, value, src, dst, &out, &err)) {
        return err;
    }
    hist.recordConv(src, dst, value, out);
    return "OK " + to_string(out);
}

static string handleBatch(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() < 3) {
        return "ERR ARG";
    }
    string src = "";
    string dst = "";
    if (!parseName(toks[1], &src) || !parseName(toks[2], &dst)) {
        return "ERR ARG";
    }
    vector<long long> values;
    for (size_t i = 3; i < toks.size(); i += 1) {
        long long value = 0;
        if (!parseSignedInt(toks[i], &value)) {
            return "ERR ARG";
        }
        values.push_back(value);
    }
    if ((int)values.size() > BATCH_MAX) {
        return "ERR TOO_MANY";
    }
    vector<long long> results;
    string err = "";
    if (!batchValues(store, src, dst, values, &results, &err)) {
        return err;
    }
    string out = "OK " + to_string(results.size());
    for (size_t i = 0; i < results.size(); i += 1) {
        out += " ";
        out += to_string(results[i]);
    }
    for (size_t i = 0; i < values.size(); i += 1) {
        hist.recordConv(src, dst, values[i], results[i]);
    }
    return out;
}

static string handleHistory(UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() != 2) {
        return "ERR ARG";
    }
    long long count = 0;
    if (!parseCount(toks[1], 1000LL, &count)) {
        return "ERR ARG";
    }
    vector<ConvRecord> rows = hist.recent((int)count);
    string out = "OK " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); i += 1) {
        out += " ";
        out += rows[i].src + ":" + rows[i].dst + ":" + to_string(rows[i].value) +
               "->" + to_string(rows[i].out);
    }
    return out;
}

static string handleUndo(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() != 2) {
        return "ERR ARG";
    }
    long long count = 0;
    if (!parseCount(toks[1], 1000LL, &count)) {
        return "ERR ARG";
    }
    int done = hist.undo(store, (int)count);
    return "OK " + to_string(done);
}

static string handleList(Store &store, const vector<string> &toks) {
    if (toks.size() == 1) {
        return listUnits(store, "", false);
    }
    if (toks.size() != 2) {
        return "ERR ARG";
    }
    string dim = "";
    if (!parseDim(toks[1], &dim)) {
        return "ERR QUERY";
    }
    return listUnits(store, dim, true);
}

static string handleScan(Store &store, const vector<string> &toks) {
    if (toks.size() != 4) {
        return "ERR ARG";
    }
    string dim = "";
    long long low = 0;
    long long high = 0;
    if (!parseDim(toks[1], &dim) || !parseSignedInt(toks[2], &low) ||
        !parseSignedInt(toks[3], &high)) {
        return "ERR QUERY";
    }
    if (low < 0 || high < low) {
        return "ERR RANGE";
    }
    int hits = countMatches(store, dim, low, high);
    vector<Unit> rows = scanFactor(store, dim, low, high);
    string out = "OK " + to_string(hits);
    for (size_t i = 0; i < rows.size(); i += 1) {
        out += " ";
        out += rows[i].name + ":" + to_string(rows[i].factor);
    }
    return out;
}

static string handleStats(Store &store, UnitHistory &hist, const vector<string> &toks) {
    if (toks.size() == 1) {
        return formatStats(store, hist);
    }
    if (toks.size() == 2 && toks[1] == "dims") {
        return formatDimReport(store);
    }
    return "ERR ARG";
}

string dispatch(Store &store, UnitHistory &hist, const string &line, bool *quit) {
    vector<string> toks = splitLine(line);
    if (toks.empty()) {
        return "";
    }
    string cmd = toks[0];
    if (cmd == "QUIT") {
        *quit = true;
        return "";
    }
    if (cmd == "DEFINE") {
        return handleDefine(store, hist, toks);
    }
    if (cmd == "REMOVE") {
        return handleRemove(store, hist, toks);
    }
    if (cmd == "CONVERT") {
        return handleConvert(store, hist, toks);
    }
    if (cmd == "BATCH") {
        return handleBatch(store, hist, toks);
    }
    if (cmd == "HISTORY") {
        return handleHistory(hist, toks);
    }
    if (cmd == "UNDO") {
        return handleUndo(store, hist, toks);
    }
    if (cmd == "LIST") {
        return handleList(store, toks);
    }
    if (cmd == "SCAN") {
        return handleScan(store, toks);
    }
    if (cmd == "STATS") {
        return handleStats(store, hist, toks);
    }
    return "ERR SYNTAX";
}

int main(void) {
    Store store;
    UnitHistory hist;
    string line = "";
    while (getline(cin, line)) {
        bool quit = false;
        string reply = dispatch(store, hist, line, &quit);
        if (quit) {
            return 0;
        }
        if (reply.empty()) {
            continue;
        }
        cout << reply << "\n";
    }
    return 0;
}
