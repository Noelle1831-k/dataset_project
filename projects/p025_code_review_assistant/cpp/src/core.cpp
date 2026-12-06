#include "app.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

struct RuleDef {
    const char *code;
    int sev;
    const char *desc;
};

static const RuleDef RULES[] = {
    {"R1_long_line", 2, "line length over 60 characters"},
    {"R2_forbidden", 3, "forbidden token for the language"},
    {"R3_duplicate", 1, "token repeated three or more times"},
    {"R4_deep_nest", 2, "brace depth of four or more"},
    {"R5_group_missing", 2, "missing identifier inside a group range"},
    {"R6_naming", 1, "identifier without lowercase letters"},
};

static const char *HELP_LINES[] = {
    "HELP",
    "  ADD <text...>",
    "  UPDATE <id> <text...>",
    "  DEL <id>",
    "  REVIEW <id>",
    "  SCORE <id>",
    "  RULES",
    "  TOP <n>",
    "  HISTORY <id>",
    "  UNDO <k>",
    "  STATS",
    "  QUIT",
};

static const int ENTRY_LANG_PY = 0;

static string lang_name(int lang) {
    if (lang == ENTRY_LANG_PY) {
        return "py";
    }
    return "c";
}

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

vector<string> words(const string &raw) {
    return proto_words(raw);
}

bool is_blank(const string &line) {
    return proto_blank(line);
}

int parse_count(const string &raw) {
    return proto_parse_count(raw);
}

Engine::Engine() {
    next_hint = 1;
}

int Engine::alloc_id() {
    int cand = store_next_id(entries, next_hint);
    next_hint = cand + 1;
    return cand;
}

int Engine::parse_id(const string &raw) {
    vector<string> parts = words(raw);
    int value = parse_count(raw);
    if (value < 1 || parts.size() != 1) {
        EngineError err;
        err.code = "BAD_ID";
        throw err;
    }
    return value;
}

int Engine::require_count(const string &raw) {
    return parse_id(raw);
}

Entry *Engine::get(const string &raw_id) {
    int eid = require_count(raw_id);
    map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        EngineError err;
        err.code = "NO_ENTRY";
        throw err;
    }
    return &it->second;
}

void Engine::push(const string &op, int id, bool has_before, const Entry &before) {
    HistoryRecord rec;
    rec.op = op;
    rec.id = id;
    rec.has_before = has_before;
    if (has_before) {
        rec.before = before;
    }
    stack.push_back(rec);
}

vector<string> Engine::add(const string &text) {
    string body = store_trim_body(text);
    if (body.empty()) {
        EngineError err;
        err.code = "MISSING_TEXT";
        throw err;
    }
    if ((int)body.size() > MAX_TEXT_LEN) {
        EngineError err;
        err.code = "TEXT_TOO_LONG";
        throw err;
    }
    int eid = alloc_id();
    Report rep = run_rules(body, lang_name(ENTRY_LANG_PY));
    entries[eid] = store_make_entry(eid, body, rep);
    Entry saved = entries[eid];
    push("ADD", eid, true, saved);
    vector<string> out;
    out.push_back("OK " + to_string(eid));
    return out;
}

vector<string> Engine::update(const string &raw_id, const string &text) {
    int eid = require_count(raw_id);
    string body = store_trim_body(text);
    map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        EngineError err;
        err.code = "NO_ENTRY";
        throw err;
    }
    if (body.empty()) {
        EngineError err;
        err.code = "MISSING_TEXT";
        throw err;
    }
    if ((int)body.size() > MAX_TEXT_LEN) {
        EngineError err;
        err.code = "TEXT_TOO_LONG";
        throw err;
    }
    Entry snapshot = it->second;
    Report rep = run_rules(body, lang_name(ENTRY_LANG_PY));
    store_touch_entry(it->second, body, rep);
    push("UPDATE", eid, true, snapshot);
    vector<string> out;
    out.push_back("OK " + to_string(eid) + " r" + to_string(it->second.rev));
    return out;
}

vector<string> Engine::remove(const string &raw_id) {
    int eid = require_count(raw_id);
    map<int, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        EngineError err;
        err.code = "NO_ENTRY";
        throw err;
    }
    Entry snapshot = it->second;
    entries.erase(it);
    if (eid < next_hint) {
        next_hint = eid;
    }
    push("DEL", eid, true, snapshot);
    vector<string> out;
    out.push_back("OK " + to_string(eid));
    return out;
}

vector<string> Engine::undo(const string &raw_k) {
    vector<string> parts = words(raw_k);
    int k = parse_count(raw_k);
    if (k < 1 || parts.size() != 1) {
        EngineError err;
        err.code = "BAD_COUNT";
        throw err;
    }
    int applied = history_apply(entries, stack, next_hint, k);
    vector<string> out;
    out.push_back("UNDO " + to_string(k) + " applied=" + to_string(applied) + " entries=" + to_string(entries.size()));
    return out;
}

vector<string> Engine::review(const string &raw_id) {
    const Entry *ent = get(raw_id);
    const Report &rep = ent->report;
    vector<string> out;
    ostringstream head;
    head << "REVIEW " << ent->id << " score=" << fmt2(rep.millis) << " grade=" << rep.grade << " lines=" << rep.lines
         << " viol=" << rep.violations.size();
    out.push_back(head.str());
    size_t i = 0;
    while (i < rep.violations.size()) {
        const Violation &v = rep.violations[i];
        out.push_back("  " + v.rule + " line=" + to_string(v.line) + " " + v.detail);
        i++;
    }
    return out;
}

vector<string> Engine::score(const string &raw_id) {
    const Entry *ent = get(raw_id);
    const Report &rep = ent->report;
    vector<string> out;
    ostringstream line;
    line << "SCORE " << ent->id << " score=" << fmt2(rep.millis) << " grade=" << rep.grade << " total=" << rep.total;
    out.push_back(line.str());
    return out;
}

vector<string> Engine::top(const string &raw_n) {
    vector<string> parts = words(raw_n);
    int n = parse_count(raw_n);
    if (parts.size() != 1 || n < 1) {
        EngineError err;
        err.code = "BAD_COUNT";
        throw err;
    }
    if (entries.empty()) {
        EngineError err;
        err.code = "EMPTY";
        throw err;
    }
    vector<Entry *> ranked;
    map<int, Entry>::iterator it;
    for (it = entries.begin(); it != entries.end(); ++it) {
        ranked.push_back(&it->second);
    }
    ranking_sort(ranked);
    int k = n < (int)ranked.size() ? n : (int)ranked.size();
    vector<string> out;
    out.push_back("TOP " + to_string(k));
    for (int idx = 0; idx < k; idx++) {
        Entry *ent = ranked[idx];
        ostringstream line;
        line << "  #" << (idx + 1) << " id=" << ent->id << " score=" << fmt2(ent->report.millis)
             << " grade=" << ent->report.grade << " rev=" << ent->rev;
        out.push_back(line.str());
    }
    return out;
}

vector<string> Engine::history_of(const string &raw_id) {
    const Entry *ent = get(raw_id);
    return history_render(*ent);
}

vector<string> Engine::stats() {
    if (entries.empty()) {
        EngineError err;
        err.code = "EMPTY";
        throw err;
    }
    StatsSummary summary = analytics_summary(entries);
    vector<string> out;
    out.push_back("STATS entries=" + to_string(summary.count) + " best=" + to_string(summary.best_id) +
                  " worst=" + to_string(summary.worst_id) + " avg=" + fmt2(summary.average) +
                  " letters=" + summary.tally);
    return out;
}

vector<string> rules_lines() {
    vector<string> out;
    out.push_back("RULES " + to_string(sizeof(RULES) / sizeof(RULES[0])));
    for (size_t i = 0; i < sizeof(RULES) / sizeof(RULES[0]); i++) {
        out.push_back("  " + string(RULES[i].code) + " sev=" + to_string(RULES[i].sev) + " " + RULES[i].desc);
    }
    return out;
}

vector<string> help_lines() {
    vector<string> out;
    for (size_t i = 0; i < sizeof(HELP_LINES) / sizeof(HELP_LINES[0]); i++) {
        out.push_back(HELP_LINES[i]);
    }
    return out;
}

vector<string> dispatch(Engine &engine, const string &line) {
    size_t start = 0;
    while (start < line.size() && is_space_char(line[start])) {
        start++;
    }
    string body = line.substr(start);
    if (body.empty()) {
        return vector<string>();
    }
    size_t cut = 0;
    while (cut < body.size() && !is_space_char(body[cut])) {
        cut++;
    }
    string cmd = body.substr(0, cut);
    size_t rest_at = cut;
    while (rest_at < body.size() && is_space_char(body[rest_at])) {
        rest_at++;
    }
    string rest = body.substr(rest_at);
    if (cmd == "ADD") {
        return engine.add(rest);
    }
    if (cmd == "UPDATE") {
        bool found = false;
        string head;
        string tail;
        proto_split_head(rest, found, head, tail);
        if (!found) {
            EngineError err;
            err.code = "SYNTAX";
            throw err;
        }
        if (tail.empty()) {
            EngineError err;
            err.code = "MISSING_TEXT";
            throw err;
        }
        return engine.update(head, tail);
    }
    if (cmd == "DEL" || cmd == "REVIEW" || cmd == "SCORE" || cmd == "TOP" || cmd == "HISTORY" || cmd == "UNDO") {
        if (words(rest).size() != 1) {
            EngineError err;
            err.code = "SYNTAX";
            throw err;
        }
        if (cmd == "DEL") {
            return engine.remove(rest);
        } else if (cmd == "REVIEW") {
            return engine.review(rest);
        } else if (cmd == "SCORE") {
            return engine.score(rest);
        } else if (cmd == "TOP") {
            return engine.top(rest);
        } else if (cmd == "HISTORY") {
            return engine.history_of(rest);
        }
        return engine.undo(rest);
    }
    if (cmd == "RULES") {
        if (!rest.empty()) {
            EngineError err;
            err.code = "SYNTAX";
            throw err;
        }
        return rules_lines();
    }
    if (cmd == "STATS") {
        if (!rest.empty()) {
            EngineError err;
            err.code = "SYNTAX";
            throw err;
        }
        return engine.stats();
    }
    if (cmd == "HELP") {
        if (!rest.empty()) {
            EngineError err;
            err.code = "SYNTAX";
            throw err;
        }
        return help_lines();
    }
    EngineError err;
    err.code = "SYNTAX";
    throw err;
}
