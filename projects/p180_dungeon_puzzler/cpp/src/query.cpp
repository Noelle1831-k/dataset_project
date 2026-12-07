#include "app.hpp"

static bool matches(const Puzzle &puzzle, int roomFilter, const string &kindFilter, int minDiff) {
    if (puzzle.difficulty < minDiff) {
        return false;
    }
    if (roomFilter != 0 && puzzle.room != roomFilter) {
        return false;
    }
    if (kindFilter != "ALL" && puzzle.kind != kindFilter) {
        return false;
    }
    return true;
}

vector<string> do_query(Store &store, const vector<string> &tok) {
    vector<string> out;
    if (!store.ready) {
        out.push_back("ERR INIT");
        return out;
    }
    if (tok.size() < 3 || tok.size() > 4) {
        out.push_back("ERR ARG");
        return out;
    }
    int roomFilter = 0;
    if (tok[1] != "ALL") {
        if (!parse_room(tok[1], store.rooms, roomFilter)) {
            out.push_back("ERR RANGE");
            return out;
        }
    }
    string kindFilter = "ALL";
    if (tok[2] != "ALL") {
        if (!is_kind(tok[2])) {
            out.push_back("ERR KIND");
            return out;
        }
        kindFilter = tok[2];
    }
    int minDiff = 0;
    if (tok.size() == 4) {
        if (!to_int_range(tok[3], 0, 100, minDiff)) {
            out.push_back("ERR RANGE");
            return out;
        }
    }
    vector<const Puzzle *> picked;
    for (size_t i = 0; i < store.puzzles.size(); i += 1) {
        if (matches(store.puzzles[i], roomFilter, kindFilter, minDiff)) {
            picked.push_back(&store.puzzles[i]);
        }
    }
    out.push_back("COUNT " + to_string(picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        const Puzzle *p = picked[i];
        string line = "PUZZLE " + to_string(p->pid) + " " + to_string(p->room) + " " +
                      p->kind + " " + to_string(p->difficulty) + " " + to_string(p->reward) +
                      " " + to_string(p->hints) + " " + to_string(p->solved);
        out.push_back(line);
    }
    out.push_back("END " + to_string(picked.size()));
    return out;
}
