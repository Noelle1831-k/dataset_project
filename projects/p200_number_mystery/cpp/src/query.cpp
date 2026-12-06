#include "app.hpp"

using namespace std;

static vector<string> filter_names() {
    static const char *items[] = {"ALL", "SOLVED", "UNSOLVED", "LIN", "ALT", "GEO", "FIB"};
    return rule_names(items, 7);
}

bool level_matches(const Level &level, const string &filt) {
    if (filt == "ALL") {
        return true;
    }
    if (filt == "SOLVED") {
        return level.solved;
    }
    if (filt == "UNSOLVED") {
        return !level.solved;
    }
    return level.gen == filt;
}

vector<string> show_level(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    string lid;
    if (!parse_identifier(toks[1], lid)) {
        return vector<string>{"ERR SYNTAX"};
    }
    Level *level = store_get(store, lid);
    if (level == NULL) {
        return vector<string>{"ERR NO_LEVEL"};
    }
    string status = level->solved ? "SOLVED" : "OPEN";
    string head = "LEVEL " + lid + " " + level->gen + " " + level->op + " " +
                  to_string(level->n) + " " + status + " " + to_string(level->attempts) +
                  " " + to_string(level->hints) + " " + to_string(level->score);
    string body = "SEQ";
    for (size_t i = 0; i < level->seq.size(); i += 1) {
        body += " " + to_string(level->seq[i]);
    }
    return vector<string>{head, body};
}

vector<string> list_levels(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    string filt;
    if (!parse_rule(toks[1], filter_names(), filt)) {
        return vector<string>{"ERR BAD_FILTER"};
    }
    vector<Level *> picked;
    vector<Level *> all = store_ordered(store);
    for (size_t i = 0; i < all.size(); i += 1) {
        if (level_matches(*all[i], filt)) {
            picked.push_back(all[i]);
        }
    }
    vector<string> lines;
    lines.push_back("LIST " + filt + " " + to_string(picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        string status = picked[i]->solved ? "SOLVED" : "OPEN";
        lines.push_back("LEVEL " + picked[i]->id + " " + picked[i]->gen + " " +
                        picked[i]->op + " " + status + " " + to_string(picked[i]->score));
    }
    return lines;
}
