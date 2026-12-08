#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool id_less(const string& left, const string& right) {
    return left < right;
}

struct ScoreOrder {
    bool operator()(const Player& left, const Player& right) const {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.kos != right.kos) {
            return left.kos > right.kos;
        }
        if (left.wins != right.wins) {
            return left.wins > right.wins;
        }
        return id_less(left.pid, right.pid);
    }
};

struct KosOrder {
    bool operator()(const Player& left, const Player& right) const {
        if (left.kos != right.kos) {
            return left.kos > right.kos;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.wins != right.wins) {
            return left.wins > right.wins;
        }
        return id_less(left.pid, right.pid);
    }
};

struct HpOrder {
    bool operator()(const Player& left, const Player& right) const {
        if (left.hp != right.hp) {
            return left.hp > right.hp;
        }
        if (left.max_hp != right.max_hp) {
            return left.max_hp > right.max_hp;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return id_less(left.pid, right.pid);
    }
};

struct IdOrder {
    bool operator()(const Player& left, const Player& right) const {
        return id_less(left.pid, right.pid);
    }
};

}  // namespace

vector<Player> filter_players(
    const vector<Player>& players, bool has_role, const string& role,
    const string& status, bool has_min_score, i64 min_score, bool has_min_hp,
    i64 min_hp, bool has_max_hp, i64 max_hp) {
    vector<Player> selected;
    for (const Player& player : players) {
        if (has_role && player.role != role) {
            continue;
        }
        if (status == "alive" && !is_alive(player)) {
            continue;
        }
        if (status == "ko" && is_alive(player)) {
            continue;
        }
        if (has_min_score && player.score < min_score) {
            continue;
        }
        if (has_min_hp && player.hp < min_hp) {
            continue;
        }
        if (has_max_hp && player.hp > max_hp) {
            continue;
        }
        selected.push_back(player);
    }
    return selected;
}

vector<Player> sort_players(const vector<Player>& players,
                            const string& mode) {
    vector<Player> ordered = players;
    if (mode == "kos") {
        sort(ordered.begin(), ordered.end(), KosOrder());
    } else if (mode == "hp") {
        sort(ordered.begin(), ordered.end(), HpOrder());
    } else if (mode == "id") {
        sort(ordered.begin(), ordered.end(), IdOrder());
    } else {
        sort(ordered.begin(), ordered.end(), ScoreOrder());
    }
    return ordered;
}

vector<Player> top_k(const vector<Player>& players, i64 limit,
                     const string& mode) {
    vector<Player> ordered = sort_players(players, mode);
    if (limit >= 0 && static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

vector<Player> leaderboard(const vector<Player>& players, i64 limit) {
    return top_k(players, limit, "score");
}

}  // namespace engine
