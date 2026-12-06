#include "app.hpp"

void history_clear(History &h) {
    h.entries.clear();
}

void history_push(History &h, const HistEntry &e) {
    h.entries.push_back(e);
    if ((int)h.entries.size() > MAX_HISTORY) {
        size_t drop = h.entries.size() - MAX_HISTORY;
        h.entries.erase(h.entries.begin(), h.entries.begin() + (long)drop);
    }
}

int history_undo(Store &st, History &h, int n) {
    int done = 0;
    while (done < n) {
        if (h.entries.empty()) {
            break;
        }
        HistEntry e = h.entries.back();
        h.entries.pop_back();
        if (e.kind == 0) {
            store_remove_exp(st, e.eid);
        } else if (e.kind == 1) {
            store_remove_trial(st, e.tid);
        } else if (e.kind == 2) {
            Experiment *exp = store_get_exp(st, e.eid);
            if (exp != NULL) {
                exp->state = e.prev;
            }
        }
        done += 1;
    }
    return done;
}

void cmd_undo(Store &st, History &h, const std::vector<std::string> &parts,
              std::vector<std::string> &out) {
    if (parts.size() != 2) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long n = 0;
    if (!parse_positive(parts[1], n)) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    int cap = (int)h.entries.size();
    int want = (int)n;
    if (n > cap) {
        want = cap;
    }
    int done = history_undo(st, h, want);
    out.push_back("OK UNDO " + std::to_string(done));
}
