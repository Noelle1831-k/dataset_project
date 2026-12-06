#include "app.hpp"

#include <algorithm>
#include <iostream>

using namespace std;

static long long score_of(const Entity &entity) {
    return static_cast<long long>(entity.rarity) * 100 + entity.count;
}

static bool rank_less(const Entity &left, const Entity &right) {
    long long left_score = score_of(left);
    long long right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.id < right.id;
}

void cmd_rank(const Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        cout << "ERR ARG\n";
        return;
    }
    long long limit = 0;
    if (!parse_integer(args[0], limit)) {
        cout << "ERR ARG\n";
        return;
    }
    if (limit < 1 || limit > 10000) {
        cout << "ERR DOMAIN\n";
        return;
    }
    const string &habitat = args[1];
    if (habitat != "ALL" && !is_habitat(habitat)) {
        cout << "ERR DOMAIN\n";
        return;
    }
    vector<Entity> pool;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (habitat == "ALL" || store.items[i].habitat == habitat) {
            pool.push_back(store.items[i]);
        }
    }
    sort(pool.begin(), pool.end(), rank_less);
    int emitted = min(static_cast<int>(limit), static_cast<int>(pool.size()));
    for (int pos = 0; pos < emitted; pos += 1) {
        const Entity &entity = pool[pos];
        cout << pos + 1 << '|' << entity.id << '|' << entity.kind << '|'
             << entity.habitat << '|' << entity.rarity << '|'
             << entity.count << '|' << entity.name << '|'
             << score_of(entity) << '\n';
    }
    cout << "END " << emitted << '\n';
}
