#include "app.hpp"

std::vector<const Shape *> ordered(const State &state, const std::string &kind) {
    std::vector<const Shape *> rows;
    for (std::size_t i = 0; i < state.shapes.size(); i += 1) {
        if (kind.empty() || state.shapes[i].kind == kind) {
            rows.push_back(&state.shapes[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Shape *a, const Shape *b) {
        if (a->area != b->area) {
            return a->area > b->area;
        }
        return a->id < b->id;
    });
    return rows;
}

bool cmdRank(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 3 && toks.size() != 4) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    ll limit = 0;
    if (!parseInteger(toks[2], limit) || !inRange(limit, 1, 1000)) {
        std::cout << "ERR ARG\n";
        return false;
    }
    std::string kind;
    if (toks.size() == 4) {
        kind = toks[3];
        if (!validKind(kind)) {
            std::cout << "ERR ARG\n";
            return false;
        }
    }
    std::vector<const Shape *> rows = ordered(state, kind);
    ll shown = std::min<ll>(limit, static_cast<ll>(rows.size()));
    std::cout << "OK RANK " << shown << "\n";
    for (ll i = 0; i < shown; i += 1) {
        const Shape &shape = *rows[static_cast<std::size_t>(i)];
        std::cout << "RANK " << (i + 1) << " " << shape.id << " " << shape.area << "\n";
    }
    return true;
}
