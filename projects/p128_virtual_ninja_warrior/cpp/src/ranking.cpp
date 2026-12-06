#include "app.hpp"

bool comes_after(const Enemy &left, const Enemy &right) {
    if (left.threat < right.threat) {
        return true;
    }
    if (left.threat == right.threat && left.id > right.id) {
        return true;
    }
    return false;
}

std::vector<Enemy> rank_enemies(std::vector<Enemy> items) {
    std::vector<Enemy> ordered = items;
    for (size_t index = 1; index < ordered.size(); index += 1) {
        Enemy current = ordered[index];
        int scan = static_cast<int>(index) - 1;
        while (scan >= 0) {
            if (!comes_after(ordered[scan], current)) {
                break;
            }
            ordered[scan + 1] = ordered[scan];
            scan -= 1;
        }
        ordered[scan + 1] = current;
    }
    return ordered;
}

bool top_k(GameState &state, int k, std::vector<Enemy> &out) {
    std::vector<Enemy> living = alive_enemies(state);
    if (k < 1 || k > static_cast<int>(living.size())) {
        return false;
    }
    std::vector<Enemy> ordered = rank_enemies(living);
    out.clear();
    for (int index = 0; index < k; index += 1) {
        out.push_back(ordered[index]);
    }
    return true;
}
