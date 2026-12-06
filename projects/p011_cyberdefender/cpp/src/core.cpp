#include "core.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>

using namespace std;

static bool all_digits(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    for (char ch : tok) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

Event::Event(const string &id, const string &source, int s, int c) {
    eid = id;
    src = source;
    sev = s;
    conf = c;
    count = 1;
}

void Event::bump() {
    if (count < 9) {
        count += 1;
    }
}

Event Event::clone() const {
    Event copy(eid, src, sev, conf);
    copy.count = count;
    copy.tags = tags;
    return copy;
}

bool Event::has_tag(const string &tag) const {
    return find(tags.begin(), tags.end(), tag) != tags.end();
}

Store::Store() {
    cap_ = 32;
    limit_ = 400;
}

vector<Event>::iterator Store::find_event(const string &eid) {
    for (auto it = events_.begin(); it != events_.end(); ++it) {
        if (it->eid == eid) {
            return it;
        }
    }
    return events_.end();
}

Event *Store::get(const string &eid) {
    auto it = find_event(eid);
    if (it == events_.end()) {
        return nullptr;
    }
    return &(*it);
}

void Store::add(const Event &ev) {
    events_.push_back(ev);
    order_.push_back(ev.eid);
}

bool Store::remove(const string &eid) {
    auto it = find_event(eid);
    if (it != events_.end()) {
        events_.erase(it);
    }
    for (auto oit = order_.begin(); oit != order_.end(); ++oit) {
        if (*oit == eid) {
            order_.erase(oit);
            break;
        }
    }
    return true;
}

int Store::total() const {
    return (int)order_.size();
}

vector<Event> Store::all() const {
    vector<Event> out;
    out.reserve(events_.size());
    for (size_t i = 0; i < order_.size(); ++i) {
        for (size_t j = 0; j < events_.size(); ++j) {
            if (events_[j].eid == order_[i]) {
                out.push_back(events_[j]);
                break;
            }
        }
    }
    return out;
}

bool Store::snapshot() {
    vector<Event> snap;
    for (const Event &ev : all()) {
        snap.push_back(ev.clone());
    }
    if ((int)history_.size() >= cap_) {
        history_.erase(history_.begin());
    }
    history_.push_back(snap);
    return true;
}

bool Store::restore(int &restored_count) {
    if (history_.empty()) {
        return false;
    }
    vector<Event> snap = history_.back();
    history_.pop_back();
    events_ = snap;
    order_.clear();
    for (const Event &ev : events_) {
        order_.push_back(ev.eid);
    }
    restored_count = (int)order_.size();
    return true;
}

int Store::apply(const string &mode, const string &src, int k) {
    return apply_batch(events_, mode, src, k);
}

string fmt_double(double x) {
    if (((x < 0.0) ? -x : x) < 1e-9) {
        x = 0.0;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "%.2f", x);
    return string(buf);
}

int parse_int(const string &tok, bool &ok) {
    ok = false;
    if (!all_digits(tok)) {
        return 0;
    }
    long long val = 0;
    for (char ch : tok) {
        val = val * 10 + (ch - '0');
        if (val > 9000000000LL) {
            return 0;
        }
    }
    ok = true;
    return (int)val;
}

bool is_id(const string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (char ch : tok) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                  ch == '_' || ch == '.' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_tag(const string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    if (!(tok[0] >= 'a' && tok[0] <= 'z')) {
        return false;
    }
    for (size_t i = 1; i < tok.size(); ++i) {
        char ch = tok[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !(line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

static string cmd_add(Store &store, const vector<string> &parts) {
    if (parts.size() != 5) {
        return "ERR SYNTAX";
    }
    if (!is_id(parts[1]) || !is_id(parts[2])) {
        return "ERR ARG";
    }
    bool sok = false;
    bool cok = false;
    int sv = parse_int(parts[3], sok);
    int cf = parse_int(parts[4], cok);
    if (!sok || !cok) {
        return "ERR ARG";
    }
    if (sv < 1 || sv > 5 || cf < 0 || cf > 100) {
        return "ERR ARG";
    }
    if (store.get(parts[1]) != nullptr) {
        return "ERR EXISTS";
    }
    if (store.total() >= 400) {
        return "ERR LIMIT";
    }
    store.add(Event(parts[1], parts[2], sv, cf));
    return "OK " + parts[1];
}

static string cmd_del(Store &store, const vector<string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    if (store.get(parts[1]) == nullptr) {
        return "ERR NOENT";
    }
    store.snapshot();
    store.remove(parts[1]);
    return "OK " + parts[1];
}

static string cmd_update(Store &store, const vector<string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == nullptr) {
        return "ERR NOENT";
    }
    bool sok = false;
    bool cok = false;
    int sv = parse_int(parts[2], sok);
    int cf = parse_int(parts[3], cok);
    if (!sok || !cok) {
        return "ERR ARG";
    }
    if (sv < 1 || sv > 5 || cf < 0 || cf > 100) {
        return "ERR ARG";
    }
    store.snapshot();
    ev->sev = sv;
    ev->conf = cf;
    ev->bump();
    return "OK " + ev->eid;
}

static string cmd_tag(Store &store, const vector<string> &parts) {
    if (parts.size() != 3) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == nullptr) {
        return "ERR NOENT";
    }
    if (!is_tag(parts[2])) {
        return "ERR ARG";
    }
    if (!ev->has_tag(parts[2])) {
        ev->tags.push_back(parts[2]);
    }
    return "OK tags=" + to_string(ev->tags.size());
}

static string cmd_rank(Store &store, const vector<string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    bool ok = false;
    int ms = parse_int(parts[1], ok);
    if (!ok || ms < 1 || ms > 5) {
        return "ERR ARG";
    }
    vector<RankRow> rows = ranked(store.all(), ms);
    string out = "RANK " + to_string(ms) + " " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        out += "\n" + rows[i].eid + ":" + fmt_double(rows[i].score);
    }
    return out;
}

static string cmd_score(Store &store, const vector<string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == nullptr) {
        return "ERR NOENT";
    }
    vector<Event> evs = store.all();
    map<string, int> counts = src_counts(evs);
    double sc = risk_score(*ev, counts);
    return "SCORE " + ev->eid + " " + fmt_double(sc) + " " + level_of(sc);
}

static string cmd_batch(Store &store, const vector<string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    if (parts[1] != "rise" && parts[1] != "fall") {
        return "ERR ARG";
    }
    bool ok = false;
    int k = parse_int(parts[3], ok);
    if (!ok || k <= 0) {
        return "ERR ARG";
    }
    if (!is_id(parts[2])) {
        return "ERR ARG";
    }
    store.snapshot();
    int n = store.apply(parts[1], parts[2], k);
    return "OK " + to_string(n);
}

static string cmd_stats(Store &store) {
    vector<Event> evs = store.all();
    Stats st = aggregate(evs);
    return "STATS n=" + to_string(st.n) + " avg=" + fmt_double(st.avg) + " max=" + fmt_double(st.max_score) +
           " min=" + fmt_double(st.min_score) + " src=" + to_string(st.srcs);
}

string execute(Store &store, const string &line) {
    vector<string> parts = tokenize(line);
    if (parts.empty()) {
        return "";
    }
    const string &cmd = parts[0];
    if (cmd == "ADD") {
        return cmd_add(store, parts);
    } else if (cmd == "DEL") {
        return cmd_del(store, parts);
    } else if (cmd == "UPDATE") {
        return cmd_update(store, parts);
    } else if (cmd == "TAG") {
        return cmd_tag(store, parts);
    } else if (cmd == "RANK") {
        return cmd_rank(store, parts);
    } else if (cmd == "SCORE") {
        return cmd_score(store, parts);
    } else if (cmd == "BATCH") {
        return cmd_batch(store, parts);
    } else if (cmd == "UNDO") {
        if (parts.size() != 1) {
            return "ERR SYNTAX";
        }
        int n = 0;
        if (!store.restore(n)) {
            return "ERR EMPTY";
        }
        return "OK " + to_string(n);
    } else if (cmd == "STATS") {
        if (parts.size() != 1) {
            return "ERR SYNTAX";
        }
        return cmd_stats(store);
    }
    return "ERR SYNTAX";
}
