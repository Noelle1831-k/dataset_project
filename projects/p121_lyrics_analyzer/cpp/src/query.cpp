#include "app.hpp"

static bool listLess(const Song *left, const Song *right) {
    if (left->words() != right->words()) {
        return left->words() > right->words();
    }
    return left->sid < right->sid;
}

std::vector<Song *> selectRange(Store &store, int low, int high) {
    std::vector<Song *> picked;
    std::vector<std::string> ids = store.ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        Song *song = store.get(ids[i]);
        int words = song->words();
        if (words >= low && words <= high) {
            picked.push_back(song);
        }
    }
    std::sort(picked.begin(), picked.end(), listLess);
    return picked;
}

Rows doList(Store &store, const Rows &args) {
    if (args.size() != 2) {
        return Rows{"ERR ARGS"};
    }
    long long low = 0;
    long long high = 0;
    if (!parseNonneg(args[0], low) || !parseNonneg(args[1], high)) {
        return Rows{"ERR NUM"};
    }
    if (low > high) {
        return Rows{"ERR RANGE"};
    }
    Rows rows;
    std::vector<Song *> picked = selectRange(store, static_cast<int>(low), static_cast<int>(high));
    for (size_t i = 0; i < picked.size(); ++i) {
        Song *song = picked[i];
        rows.push_back("LIST " + song->sid + " " + std::to_string(song->words()) +
                       " " + std::to_string(sentiment(*song)));
    }
    if (rows.empty()) {
        return Rows{"LIST EMPTY"};
    }
    return rows;
}
