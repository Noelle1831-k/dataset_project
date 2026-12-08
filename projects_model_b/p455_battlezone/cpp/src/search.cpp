#include "common.hpp"
using namespace std;
using namespace engine;

vector<const Tank *> engine::filter_tanks(const vector<const Tank *> &tanks,
                                          const optional<string> &kind, bool alive_only) {
    vector<const Tank *> rows;
    for (const Tank *tank : tanks) {
        if (alive_only && !tank->alive) continue;
        if (kind && tank->kind != *kind) continue;
        rows.push_back(tank);
    }
    sort(rows.begin(), rows.end(), [](const Tank *left, const Tank *right) {
        return left->ident < right->ident;
    });
    return rows;
}

vector<const Tank *> engine::rank_tanks(const vector<const Tank *> &tanks, i64 top) {
    vector<const Tank *> rows = tanks;
    sort(rows.begin(), rows.end(), [](const Tank *left, const Tank *right) {
        if (left->kills != right->kills) return left->kills > right->kills;
        if (left->score != right->score) return left->score > right->score;
        if (left->hp != right->hp) return left->hp > right->hp;
        return left->ident < right->ident;
    });
    if (top < static_cast<i64>(rows.size())) rows.resize(static_cast<size_t>(top));
    return rows;
}

i64 engine::range_between(const Tank &left, const Tank &right) {
    return llabs(left.x - right.x) + llabs(left.y - right.y);
}
