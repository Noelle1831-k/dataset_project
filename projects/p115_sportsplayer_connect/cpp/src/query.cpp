#include "app.hpp"

using namespace std;

int overlap_of(const Player &first, const Player &second) {
    int left = first.start > second.start ? first.start : second.start;
    int right = first.end < second.end ? first.end : second.end;
    if (right <= left) {
        return 0;
    }
    return right - left;
}

int skill_gap(const Player &first, const Player &second) {
    int gap = first.skill - second.skill;
    if (gap < 0) {
        gap = -gap;
    }
    return gap;
}

vector<Row> build_candidates(const Store &store, const Player &target) {
    vector<Row> rows;
    for (int i = 0; i < (int)store.players.size(); i++) {
        const Player &player = store.players[i];
        if (player.pid == target.pid) {
            continue;
        }
        if (player.sport != target.sport) {
            continue;
        }
        int overlap = overlap_of(target, player);
        if (overlap <= 0) {
            continue;
        }
        Row row;
        row.pid = player.pid;
        row.overlap = overlap;
        row.gap = skill_gap(target, player);
        row.score = score_of(overlap, row.gap);
        rows.push_back(row);
    }
    return rows;
}

int compatible_pair_count(const Store &store) {
    int total = 0;
    for (int i = 0; i + 1 < (int)store.players.size(); i++) {
        for (int j = i + 1; j < (int)store.players.size(); j++) {
            if (store.players[i].sport != store.players[j].sport) {
                continue;
            }
            if (overlap_of(store.players[i], store.players[j]) > 0) {
                total += 1;
            }
        }
    }
    return total;
}

int players_with_games(const Store &store) {
    int count = 0;
    for (int i = 0; i < (int)store.players.size(); i++) {
        if (store.players[i].games > 0) {
            count += 1;
        }
    }
    return count;
}
