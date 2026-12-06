#include "app.hpp"

static bool list_before(const Entry &a, const Entry &b) {
    if (a.cents != b.cents) {
        return a.cents > b.cents;
    }
    if (a.cat != b.cat) {
        return a.cat < b.cat;
    }
    return a.id < b.id;
}

std::string do_list(State &state, const std::vector<std::string> &toks) {
    std::vector<Entry> pool;
    if (toks.size() == 2) {
        if (!valid_cat(toks[1])) {
            return ERR_DOMAIN;
        }
        for (std::map<std::string, Entry>::iterator it = state.entries.begin();
             it != state.entries.end(); ++it) {
            if (it->second.cat == toks[1]) {
                pool.push_back(it->second);
            }
        }
    } else {
        for (std::map<std::string, Entry>::iterator it = state.entries.begin();
             it != state.entries.end(); ++it) {
            pool.push_back(it->second);
        }
    }
    std::sort(pool.begin(), pool.end(), list_before);
    long long total = 0;
    for (std::size_t i = 0; i < pool.size(); ++i) {
        total += pool[i].cents;
    }
    std::string out = "LIST " + std::to_string(pool.size()) + " " + std::to_string(total);
    for (std::size_t i = 0; i < pool.size(); ++i) {
        out += "\n" + pool[i].id + " " + pool[i].kind + " " + pool[i].cat + " " +
               std::to_string(pool[i].cents);
    }
    return out;
}
