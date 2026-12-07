#include "app.hpp"

using namespace std;

static const size_t UNDO_CAP = 64;
static const size_t HISTORY_CAP = 500;

void history_push(History &hist, const string &action, int id, const Inverse *inv) {
    hist.seq += 1;
    Entry entry;
    entry.seq = hist.seq;
    entry.action = action;
    entry.id = id;
    hist.entries.push_back(entry);
    if (hist.entries.size() > HISTORY_CAP) {
        hist.entries.erase(hist.entries.begin());
    }
    if (inv == NULL) {
        return;
    }
    hist.stack.push_back(*inv);
    if (hist.stack.size() > UNDO_CAP) {
        hist.stack.erase(hist.stack.begin());
    }
}

int history_depth(const History &hist) {
    return static_cast<int>(hist.stack.size());
}

bool history_record(Store &store, int rid, const string &tag, const string &direction) {
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        return false;
    }
    if (direction == "add") {
        for (size_t i = 0; i < rec->tags.size(); ++i) {
            if (rec->tags[i] == tag) {
                return true;
            }
        }
        if (rec->tags.size() >= 8) {
            return false;
        }
        rec->tags.push_back(tag);
        return true;
    }
    for (size_t i = 0; i < rec->tags.size(); ++i) {
        if (rec->tags[i] == tag) {
            rec->tags.erase(rec->tags.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool apply_inverse(Store &store, const Inverse &inv) {
    const string &op = inv.op;
    if (op == "DEL") {
        Record dropped;
        store_drop(store, inv.id, dropped);
        return true;
    }
    if (op == "RESTORE") {
        store_put(store, inv.rec);
        return true;
    }
    if (op == "FIELDS") {
        Record *rec = store_get(store, inv.id);
        if (rec == NULL) {
            return false;
        }
        rec->sev = inv.sev;
        rec->ts = inv.ts;
        rec->msg = inv.msg;
        return true;
    }
    if (op == "STATUS") {
        Record *rec = store_get(store, inv.id);
        if (rec == NULL) {
            return false;
        }
        rec->status = inv.status;
        return true;
    }
    return false;
}

vector<string> cmd_undo(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    while (!hist.stack.empty()) {
        Inverse inv = hist.stack.back();
        hist.stack.pop_back();
        bool ok = false;
        if (inv.op == "RMTAG") {
            ok = history_record(store, inv.id, inv.tag, "remove");
        } else if (inv.op == "ADDTAG") {
            ok = history_record(store, inv.id, inv.tag, "add");
        } else {
            ok = apply_inverse(store, inv);
        }
        if (ok) {
            char buffer[64];
            snprintf(buffer, sizeof(buffer), "UNDO %s %d", inv.op.c_str(), inv.id);
            lines.push_back(string(buffer));
            return lines;
        }
    }
    lines.push_back("ERR EMPTY");
    return lines;
}

vector<string> cmd_history(const History &hist, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long limit = 0;
    if (!parse_int_token(tokens[1], limit) || limit < 1 || limit > 500) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Entry> rows;
    long index = static_cast<long>(hist.entries.size()) - 1;
    while (index >= 0 && static_cast<long long>(rows.size()) < limit) {
        rows.push_back(hist.entries[static_cast<size_t>(index)]);
        index -= 1;
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "HIST %d", static_cast<int>(rows.size()));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < rows.size(); ++i) {
        snprintf(buffer, sizeof(buffer), "%d %s %d", rows[i].seq, rows[i].action.c_str(), rows[i].id);
        lines.push_back(string(buffer));
    }
    return lines;
}

vector<string> cmd_depth(const History &hist) {
    vector<string> lines;
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "DEPTH %d", history_depth(hist));
    lines.push_back(string(buffer));
    return lines;
}
