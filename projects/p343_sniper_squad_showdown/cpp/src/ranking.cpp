#include "app.hpp"

namespace ranking {

bool comesFirst(const Sniper *a, const Sniper *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->kills != b->kills) {
        return a->kills > b->kills;
    }
    return a->id < b->id;
}

std::vector<const Sniper *> ordered(const State &state) {
    std::vector<const Sniper *> rows;
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        rows.push_back(&state.snipers[i]);
    }
    std::sort(rows.begin(), rows.end(), comesFirst);
    return rows;
}

std::string leader(const State &state) {
    std::vector<const Sniper *> rows = ordered(state);
    if (rows.empty()) {
        return "NONE";
    }
    return rows[0]->id;
}

std::vector<std::string> queryRank(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (toks.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int limit = 0;
    if (!parser::parseRange(toks[2], 0, 24, limit)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    std::vector<const Sniper *> rows = ordered(state);
    if (limit == 0 || rows.empty()) {
        out.push_back("RANK EMPTY");
        return out;
    }
    int position = 1;
    while (position <= limit && position <= static_cast<int>(rows.size())) {
        const Sniper *rec = rows[position - 1];
        out.push_back("RANK " + std::to_string(position) + " " + rec->id + " " +
                      std::to_string(rec->score) + " " + std::to_string(rec->kills));
        position += 1;
    }
    return out;
}

}
