#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool before_ranked(const Ranked &left, const Ranked &right) {
    if (left.score != right.score) return left.score > right.score;
    if (left.player.goal != right.player.goal) return left.player.goal > right.player.goal;
    if (left.player.res != right.player.res) return left.player.res > right.player.res;
    return left.player.ident < right.player.ident;
}
} // namespace

BoardResult engine::srch_top_k(const vector<Player> &players, i64 target, int limit,
                               optional<int> role, i64 min_score) {
    vector<Ranked> selected;
    for (const Player &player : players) {
        i64 score = dom_score(player, target);
        if (role.has_value() && player.role != *role) continue;
        if (score < min_score) continue;
        selected.push_back(Ranked{player, score});
    }
    sort(selected.begin(), selected.end(), before_ranked);
    BoardResult board;
    board.total = static_cast<int>(selected.size());
    const size_t keep = min(static_cast<size_t>(limit), selected.size());
    board.ranked.assign(selected.begin(), selected.begin() + static_cast<long>(keep));
    return board;
}
