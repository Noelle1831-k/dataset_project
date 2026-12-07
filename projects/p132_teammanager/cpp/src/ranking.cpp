#include "app.hpp"

bool better(const Player& left, const Player& right) {
    int leftPower = playerPower(left);
    int rightPower = playerPower(right);
    if (leftPower != rightPower) {
        return leftPower > rightPower;
    }
    if (left.skill != right.skill) {
        return left.skill > right.skill;
    }
    return left.id < right.id;
}

std::vector<Player> selectTop(std::vector<Player> pool, int limit) {
    std::vector<Player> picked;
    int want = limit < static_cast<int>(pool.size()) ? limit : static_cast<int>(pool.size());
    for (int slot = 0; slot < want; slot += 1) {
        int best = slot;
        for (int idx = slot + 1; idx < static_cast<int>(pool.size()); idx += 1) {
            if (better(pool[idx], pool[best])) {
                best = idx;
            }
        }
        if (best != slot) {
            Player held = pool[slot];
            pool[slot] = pool[best];
            pool[best] = held;
        }
        picked.push_back(pool[slot]);
    }
    return picked;
}

std::vector<std::string> rankingView(const TeamState& state, int limit) {
    std::vector<Player> rows = selectTop(state.players, limit);
    std::vector<std::string> lines;
    for (std::size_t pos = 0; pos < rows.size(); pos += 1) {
        lines.push_back("RANK " + std::to_string(static_cast<int>(pos) + 1) + " " +
                        rows[pos].id + " " + std::to_string(playerPower(rows[pos])));
    }
    lines.push_back("END " + std::to_string(rows.size()));
    return lines;
}
