#include "core.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>

using namespace std;

static const char *ERR_SYNTAX = "ERR SYNTAX";
static const char *ERR_ARGS = "ERR ARGS";
static const char *ERR_DUP = "ERR DUP";
static const char *ERR_DOMAIN = "ERR DOMAIN";
static const char *ERR_MISSING = "ERR MISSING";
static const char *ERR_UNDO = "ERR UNDO_EMPTY";

static int arityOf(const string &cmd) {
    if (cmd == "INCOME" || cmd == "SETGOAL") {
        return 3;
    }
    if (cmd == "EXPENSE") {
        return 4;
    }
    if (cmd == "DEL" || cmd == "OPTIMIZE" || cmd == "SUGGEST") {
        return 2;
    }
    return 0;
}

bool isIntegerToken(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    size_t start = tok[0] == '-' ? 1 : 0;
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
    }
    if (tok.size() - start > 1 && tok[start] == '0') {
        return false;
    }
    return tok.size() - start < 19;
}

bool parseCents(const string &tok, long long &out) {
    if (!isIntegerToken(tok)) {
        return false;
    }
    long long v = 0;
    size_t start = tok[0] == '-' ? 1 : 0;
    for (size_t i = start; i < tok.size(); i++) {
        v = v * 10 + (long long)(tok[i] - '0');
    }
    out = tok[0] == '-' ? -v : v;
    return true;
}

bool validCat(const string &cat) {
    if (cat.empty() || (int)cat.size() > MAX_CAT) {
        return false;
    }
    for (size_t i = 0; i < cat.size(); i++) {
        char c = cat[i];
        if (!islower((unsigned char)c) && !isdigit((unsigned char)c) && c != '_') {
            return false;
        }
    }
    return true;
}

bool validId(const string &ident) {
    if (ident.empty() || ident.size() > 12) {
        return false;
    }
    size_t k = 0;
    while (k < ident.size()) {
        char c = ident[k];
        bool ok = isalnum((unsigned char)c) || c == '-' || c == '_';
        if (!ok) {
            return false;
        }
        k++;
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> toks;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i++;
        }
        size_t begin = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i++;
        }
        if (i > begin) {
            toks.push_back(line.substr(begin, i - begin));
        }
    }
    return toks;
}

Engine::Engine() {
    calls = 0;
}

void Engine::push(const string &op, const Entry &payload) {
    ledger.push_back(make_pair(op, payload));
}

vector<Entry> Engine::expenses() const {
    vector<Entry> out;
    for (const auto &kv : entries) {
        if (kv.second.kind == "OUT") {
            out.push_back(kv.second);
        }
    }
    return out;
}

vector<Entry> Engine::incomes() const {
    vector<Entry> out;
    for (const auto &kv : entries) {
        if (kv.second.kind == "IN") {
            out.push_back(kv.second);
        }
    }
    return out;
}

string Engine::run(const string &line) {
    calls += 1;
    vector<string> toks = tokenize(line);
    if (toks.empty()) {
        return "";
    }
    string cmd = toks[0];
    if (cmd != "INCOME" && cmd != "EXPENSE" && cmd != "DEL" && cmd != "SETGOAL" && cmd != "LIST" &&
        cmd != "REPORT" && cmd != "OPTIMIZE" && cmd != "SUGGEST" && cmd != "UNDO" && cmd != "STATS") {
        return ERR_SYNTAX;
    }
    int need = arityOf(cmd);
    if (need > 0 && (int)toks.size() != need) {
        return ERR_ARGS;
    }
    if (need == 0 && toks.size() > 2) {
        return ERR_ARGS;
    }
    if (cmd == "INCOME") {
        return doIncome(toks);
    } else if (cmd == "EXPENSE") {
        return doExpense(toks);
    } else if (cmd == "DEL") {
        return doDel(toks);
    } else if (cmd == "SETGOAL") {
        return doSetGoal(toks);
    } else if (cmd == "LIST") {
        return doList(toks);
    } else if (cmd == "REPORT") {
        return doReport();
    } else if (cmd == "OPTIMIZE") {
        return doOptimize(toks);
    } else if (cmd == "SUGGEST") {
        return doSuggest(toks);
    } else if (cmd == "UNDO") {
        return doUndo();
    }
    return doStats();
}

string Engine::doIncome(const vector<string> &toks) {
    string ident = toks[1];
    if (!validId(ident)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!parseCents(toks[2], cents)) {
        return ERR_SYNTAX;
    }
    if (cents < 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    if (entries.count(ident) > 0) {
        return ERR_DUP;
    }
    Entry e;
    e.id = ident;
    e.kind = "IN";
    e.cat = "-";
    e.cents = cents;
    entries[ident] = e;
    Entry snap = entries[ident];
    push("INCOME", snap);
    return "OK INCOME " + ident;
}

string Engine::doExpense(const vector<string> &toks) {
    string ident = toks[1];
    string cat = toks[2];
    if (!validId(ident) || !validCat(cat)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!parseCents(toks[3], cents)) {
        return ERR_SYNTAX;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    if (entries.count(ident) > 0) {
        return ERR_DUP;
    }
    Entry e;
    e.id = ident;
    e.kind = "OUT";
    e.cat = cat;
    e.cents = cents;
    entries[ident] = e;
    Entry snap = entries[ident];
    push("EXPENSE", snap);
    return "OK EXPENSE " + ident;
}

string Engine::doDel(const vector<string> &toks) {
    string ident = toks[1];
    if (entries.count(ident) == 0) {
        return ERR_MISSING;
    }
    push("DEL", entries[ident]);
    entries.erase(ident);
    return "OK DEL " + ident;
}

string Engine::doSetGoal(const vector<string> &toks) {
    string cat = toks[1];
    if (!validCat(cat)) {
        return ERR_DOMAIN;
    }
    long long cents = 0;
    if (!parseCents(toks[2], cents)) {
        return ERR_SYNTAX;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        return ERR_DOMAIN;
    }
    Entry snap;
    snap.id = cat;
    snap.kind = "GOAL";
    snap.cat = goals.count(cat) > 0 ? "1" : "0";
    snap.cents = goals.count(cat) > 0 ? goals[cat] : -1;
    push("GOAL", snap);
    goals[cat] = cents;
    char buf[96];
    snprintf(buf, sizeof(buf), "OK GOAL %s %lld", cat.c_str(), cents);
    return string(buf);
}

string Engine::doList(const vector<string> &toks) {
    vector<Entry> pool;
    if (toks.size() == 2) {
        if (!validCat(toks[1])) {
            return ERR_DOMAIN;
        }
        vector<Entry> exps = expenses();
        for (const Entry &e : exps) {
            if (e.cat == toks[1]) {
                pool.push_back(e);
            }
        }
    } else {
        for (const auto &kv : entries) {
            pool.push_back(kv.second);
        }
    }
    sort(pool.begin(), pool.end(), [](const Entry &a, const Entry &b) {
        if (a.cents != b.cents) {
            return a.cents > b.cents;
        }
        if (a.cat != b.cat) {
            return a.cat < b.cat;
        }
        return a.id < b.id;
    });
    long long total = 0;
    for (const Entry &e : pool) {
        total += e.cents;
    }
    char head[96];
    snprintf(head, sizeof(head), "LIST %d %lld", (int)pool.size(), total);
    string out = string(head);
    for (const Entry &e : pool) {
        char row[128];
        snprintf(row, sizeof(row), "\n%s %s %s %lld", e.id.c_str(), e.kind.c_str(), e.cat.c_str(), e.cents);
        out += row;
    }
    return out;
}

string Engine::doReport() {
    map<string, long long> spans = aggregate(expenses(), true);
    vector<pair<string, long long>> rows;
    for (const auto &kv : spans) {
        rows.push_back(kv);
    }
    sort(rows.begin(), rows.end(), [](const pair<string, long long> &a, const pair<string, long long> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    string out;
    bool first = true;
    for (const auto &kv : rows) {
        string cat = kv.first;
        long long spent = kv.second;
        long long goal = goals.count(cat) > 0 ? goals[cat] : 0;
        string ratio;
        string status;
        if (goal > 0) {
            ratio = pct(spent, goal);
            if (spent > goal) {
                status = "OVER";
            } else if (spent == goal) {
                status = "MET";
            } else {
                status = "UNDER";
            }
        } else {
            ratio = "-";
            status = "NONE";
        }
        char row[192];
        snprintf(row, sizeof(row), "R %s %lld %lld %s %s", cat.c_str(), spent, goal, ratio.c_str(), status.c_str());
        if (!first) {
            out += "\n";
        }
        out += row;
        first = false;
    }
    long long inc = 0;
    for (const Entry &e : incomes()) {
        inc += e.cents;
    }
    long long spent = 0;
    for (const Entry &e : expenses()) {
        spent += e.cents;
    }
    long long bal = inc - spent;
    string rate = pct(bal, inc);
    char tail[192];
    snprintf(tail, sizeof(tail), "BAL %lld %lld %lld %s", inc, spent, bal, rate.c_str());
    if (!first) {
        out += "\n";
    }
    return out + tail;
}

string Engine::doOptimize(const vector<string> &toks) {
    long long target = 0;
    if (!parseCents(toks[1], target)) {
        return ERR_SYNTAX;
    }
    if (target <= 0) {
        return ERR_DOMAIN;
    }
    CutPlan plan = greedyCut(expenses(), target);
    long long total = 0;
    for (const Entry &e : expenses()) {
        total += e.cents;
    }
    if (!plan.possible) {
        char buf[64];
        snprintf(buf, sizeof(buf), "OPT IMPOSSIBLE %lld", plan.acc);
        return string(buf);
    }
    char head[96];
    snprintf(head, sizeof(head), "OPT %d %lld %lld", (int)plan.chosen.size(), plan.acc, total - plan.acc);
    string out = head;
    for (const Entry &e : plan.chosen) {
        char row[128];
        snprintf(row, sizeof(row), "\n%s %s %lld", e.id.c_str(), e.cat.c_str(), e.cents);
        out += row;
    }
    return out;
}

string Engine::doSuggest(const vector<string> &toks) {
    long long n = 0;
    if (!parseCents(toks[1], n)) {
        return ERR_SYNTAX;
    }
    if (n <= 0) {
        return ERR_DOMAIN;
    }
    map<string, long long> spans = aggregate(expenses(), true);
    long long total = 0;
    for (const auto &kv : spans) {
        total += kv.second;
    }
    vector<pair<string, long long>> items = topCategories(spans, (int)n);
    char head[64];
    snprintf(head, sizeof(head), "SUG %d", (int)items.size());
    string out = head;
    for (const auto &it : items) {
        out += "\n" + it.first + " ";
        char buf[96];
        snprintf(buf, sizeof(buf), "%lld %s", it.second, pct(it.second, total).c_str());
        out += buf;
    }
    return out;
}

string Engine::doUndo() {
    if (ledger.empty()) {
        return ERR_UNDO;
    }
    pair<string, Entry> act = ledger.back();
    ledger.pop_back();
    const Entry &snap = act.second;
    if (act.first == "INCOME" || act.first == "EXPENSE") {
        entries.erase(snap.id);
    } else if (act.first == "DEL") {
        entries[snap.id] = snap;
    } else if (act.first == "GOAL") {
        if (snap.cents < 0) {
            goals.erase(snap.id);
        } else {
            goals[snap.id] = snap.cents;
        }
    }
    return "OK UNDO " + act.first;
}

string Engine::doStats() {
    vector<Entry> allr;
    for (const auto &kv : entries) {
        allr.push_back(kv.second);
    }
    long long mn = 0;
    long long mx = 0;
    double avg = 0.0;
    balanceStats(allr, mn, mx, avg);
    int cats = (int)aggregate(expenses(), true).size();
    char buf[256];
    snprintf(buf, sizeof(buf), "STATS inc=%d exp=%d cats=%d goals=%d ledger=%d max=%lld min=%lld avg=%s",
             (int)incomes().size(), (int)expenses().size(), cats, (int)goals.size(), (int)ledger.size(), mx, mn,
             fmt2(avg).c_str());
    return string(buf);
}
