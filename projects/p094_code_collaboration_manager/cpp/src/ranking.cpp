#include "app.hpp"

struct Cand {
    std::string did;
    int skill;
    int load;
};

std::string handleReview(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 2)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    if (!validId(fid)) {
        return "ERR ARG";
    }
    CodeFile *item = store.code(fid);
    if (item == NULL) {
        return "ERR NOTFOUND";
    }
    std::vector<Cand> pool;
    std::map<std::string, Dev>::iterator it = store.devs.begin();
    while (it != store.devs.end()) {
        Dev &dev = it->second;
        bool skip = dev.did == item->owner;
        if (!skip && item->locked && dev.did == item->lock) {
            skip = true;
        }
        if (!skip) {
            Cand cand;
            cand.did = dev.did;
            cand.skill = dev.skill;
            cand.load = store.lockLoad(dev.did);
            pool.push_back(cand);
        }
        ++it;
    }
    std::sort(pool.begin(), pool.end(), [](const Cand &a, const Cand &b) {
        if (a.skill != b.skill) {
            return a.skill > b.skill;
        }
        if (a.load != b.load) {
            return a.load < b.load;
        }
        return a.did < b.did;
    });
    if (pool.empty()) {
        return "ERR NOCAND";
    }
    std::string second = pool.size() > 1 ? pool[1].did : "-";
    return "REVIEW " + fid + " " + pool[0].did + " " + second;
}

std::string handleTop(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 2)) {
        return "ERR SYNTAX";
    }
    long long limit = 0;
    if (!inRange(tokens[1], 1, 50, limit)) {
        return "ERR ARG";
    }
    std::vector<Dev *> ranked;
    std::map<std::string, Dev>::iterator it = store.devs.begin();
    while (it != store.devs.end()) {
        ranked.push_back(&it->second);
        ++it;
    }
    std::sort(ranked.begin(), ranked.end(), [](Dev *a, Dev *b) {
        if (a->commits != b->commits) {
            return a->commits > b->commits;
        }
        if (a->changed != b->changed) {
            return a->changed > b->changed;
        }
        return a->did < b->did;
    });
    long long shown = static_cast<long long>(ranked.size());
    if (shown > limit) {
        shown = limit;
    }
    std::string out = "TOP " + std::to_string(shown);
    for (long long idx = 0; idx < shown; idx++) {
        Dev *dev = ranked[static_cast<std::size_t>(idx)];
        out += "\nT " + std::to_string(idx + 1) + " " + dev->did + " " + std::to_string(dev->commits) + " " +
            std::to_string(dev->changed) + " " + std::to_string(dev->skill);
    }
    return out;
}
