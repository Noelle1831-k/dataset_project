#include "common.hpp"

namespace engine {

namespace {

struct HeroLess {
    std::string mode;

    bool operator()(const Hero *a, const Hero *b) const {
        if (mode == "NAME") {
            if (a->name != b->name) {
                return a->name < b->name;
            }
        } else if (mode == "GOLD") {
            if (a->gold != b->gold) {
                return a->gold > b->gold;
            }
        } else if (mode == "HP") {
            if (a->hp != b->hp) {
                return a->hp > b->hp;
            }
        } else if (mode == "ID") {
            if (a->hid != b->hid) {
                return a->hid < b->hid;
            }
        } else if (a->score != b->score) {
            return a->score > b->score;
        }
        if (a->gold != b->gold) {
            return a->gold > b->gold;
        }
        return a->hid < b->hid;
    }
};

bool knownSort(const std::string &token) {
    return token == "SCORE" || token == "GOLD" || token == "HP"
        || token == "NAME" || token == "ID";
}

Outcome badArg() {
    Outcome out;
    out.status = Status::BadArg;
    out.lines.push_back("ERR ARG");
    return out;
}

}  // namespace

std::vector<Hero *> topK(Registry &registry, i64 k) {
    std::vector<Hero *> rows = registry.all();
    HeroLess less;
    less.mode = "SCORE";
    std::sort(rows.begin(), rows.end(), less);
    if (k < static_cast<i64>(rows.size())) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

Outcome renderFilter(Registry &registry, const std::vector<Pair> &pairs) {
    std::string klass;
    bool hasClass = false;
    const std::string *rawClass = lookup(pairs, "class");
    if (rawClass != nullptr) {
        if (parseEnum(*rawClass, klass) != Status::Ok || !isClass(klass)) {
            return badArg();
        }
        hasClass = true;
    }
    i64 minGold = 0;
    const std::string *rawGold = lookup(pairs, "min_gold");
    if (rawGold != nullptr) {
        if (parseInt(*rawGold, minGold) != Status::Ok || !inRange(minGold, 0, 1000000)) {
            return badArg();
        }
    }
    i64 limit = kMaxHeroes;
    const std::string *rawLimit = lookup(pairs, "limit");
    if (rawLimit != nullptr) {
        if (parseInt(*rawLimit, limit) != Status::Ok || !inRange(limit, 1, kMaxHeroes)) {
            return badArg();
        }
    }
    std::string sortToken = "SCORE";
    const std::string *rawSort = lookup(pairs, "sort");
    if (rawSort != nullptr) {
        if (parseEnum(*rawSort, sortToken) != Status::Ok || !knownSort(sortToken)) {
            return badArg();
        }
    }
    std::vector<Hero *> candidates;
    std::vector<Hero *> roster = registry.all();
    for (size_t i = 0; i < roster.size(); ++i) {
        Hero *hero = roster[i];
        if (hasClass && hero->klass != klass) {
            continue;
        }
        if (hero->gold < minGold) {
            continue;
        }
        candidates.push_back(hero);
    }
    HeroLess less;
    less.mode = sortToken;
    std::sort(candidates.begin(), candidates.end(), less);
    i64 matched = static_cast<i64>(candidates.size());
    if (limit < static_cast<i64>(candidates.size())) {
        candidates.resize(static_cast<size_t>(limit));
    }
    Outcome out;
    out.lines.push_back("OK REPORT mode=filter matched=" + num(matched)
                        + " shown=" + num(static_cast<i64>(candidates.size())));
    for (size_t i = 0; i < candidates.size(); ++i) {
        out.lines.push_back(matchLine(*candidates[i]));
    }
    return out;
}

Outcome renderBoard(Registry &registry, const std::vector<Pair> &pairs) {
    i64 k = 3;
    const std::string *rawK = lookup(pairs, "k");
    if (rawK != nullptr) {
        if (parseInt(*rawK, k) != Status::Ok || !inRange(k, 1, kMaxHeroes)) {
            return badArg();
        }
    }
    std::vector<Hero *> rows = topK(registry, k);
    Outcome out;
    out.lines.push_back("OK REPORT mode=board k=" + num(k)
                        + " total=" + num(registry.count()));
    for (size_t i = 0; i < rows.size(); ++i) {
        std::ostringstream line;
        line << "RANK " << (i + 1) << " id=" << rows[i]->hid
             << " name=" << rows[i]->name << " score=" << rows[i]->score;
        out.lines.push_back(line.str());
    }
    return out;
}

}  // namespace engine
