#include "app.hpp"

#include <algorithm>

static bool rank_less(const RaceCar *a, const RaceCar *b) {
    if (a->progress != b->progress) {
        return a->progress > b->progress;
    }
    if (a->damage != b->damage) {
        return a->damage < b->damage;
    }
    return a->cid < b->cid;
}

std::vector<const RaceCar *> ranked_cars(const Race &race) {
    std::vector<const RaceCar *> board;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        board.push_back(&race.cars[i]);
    }
    std::sort(board.begin(), board.end(), rank_less);
    return board;
}

std::vector<const RaceCar *> top_k(const Race &race, int k) {
    std::vector<const RaceCar *> board = ranked_cars(race);
    int limit = k;
    if (limit > static_cast<int>(board.size())) {
        limit = static_cast<int>(board.size());
    }
    if (limit < 1) {
        limit = 1;
    }
    std::vector<const RaceCar *> out;
    for (int i = 0; i < limit && i < static_cast<int>(board.size()); i += 1) {
        out.push_back(board[i]);
    }
    return out;
}

const RaceCar *leader_of(const Race &race) {
    std::vector<const RaceCar *> board = ranked_cars(race);
    if (board.empty()) {
        return NULL;
    }
    return board[0];
}
