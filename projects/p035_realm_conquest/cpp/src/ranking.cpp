#include "app.hpp"

int score_of(const Realm &realm) {
    return realm.troops * 3 + realm.gold * 2 + realm.defense * 5;
}

std::vector<std::string> rank(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!store.active) {
        out.push_back("ERR UNINIT");
        return out;
    }
    if (args.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    int limit = parser::parse_int(args[0]);
    if (limit == INT_MIN || limit < 1 || limit > 1000) {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<Realm *> rows = find_owned(store);
    std::sort(rows.begin(), rows.end(), [](Realm *left, Realm *right) {
        int left_score = score_of(*left);
        int right_score = score_of(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->rid < right->rid;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(limit);
    }
    out.push_back("RANK " + std::to_string(rows.size()));
    for (Realm *realm : rows) {
        out.push_back(std::to_string(realm->rid) + " " + std::to_string(score_of(*realm)));
    }
    return out;
}

Realm *leader(Store &store) {
    if (store.realms.empty()) {
        return nullptr;
    }
    Realm *best = &store.realms[0];
    int best_score = score_of(*best);
    for (int i = 1; i < static_cast<int>(store.realms.size()); i += 1) {
        Realm &realm = store.realms[i];
        int current = score_of(realm);
        if (current > best_score || (current == best_score && realm.rid < best->rid)) {
            best = &realm;
            best_score = current;
        }
    }
    return best;
}
