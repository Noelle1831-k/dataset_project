#include "app.hpp"

bool rankLess(const Survivor &a, const Survivor &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.hp != b.hp) {
        return a.hp > b.hp;
    }
    return a.sid < b.sid;
}

std::vector<const Survivor *> selectTop(const World &world, int k) {
    std::vector<const Survivor *> ordered;
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        ordered.push_back(&world.survivors[i]);
    }
    std::sort(ordered.begin(), ordered.end(),
        [](const Survivor *a, const Survivor *b) {
            return rankLess(*a, *b);
        });
    if (k > static_cast<int>(ordered.size())) {
        k = static_cast<int>(ordered.size());
    }
    if (k < 0) {
        k = 0;
    }
    ordered.resize(static_cast<std::size_t>(k));
    return ordered;
}

std::string cmdRank(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 2);
    int k = parseInteger(tokens[1]);
    if (k <= 0) {
        throw AppError{"ARG"};
    }
    std::vector<const Survivor *> rows = selectTop(world, k);
    std::string out = "RANK " + std::to_string(rows.size());
    for (std::size_t pos = 0; pos < rows.size(); ++pos) {
        const Survivor *s = rows[pos];
        out += "\nR " + std::to_string(static_cast<int>(pos) + 1) + " " +
            s->sid + " " + std::to_string(s->score) + " " +
            std::to_string(s->hp) + " " + std::to_string(s->zone);
    }
    return out;
}
