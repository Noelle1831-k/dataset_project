#include "app.hpp"

std::vector<const Shape *> byId(const State &state) {
    std::vector<const Shape *> rows;
    for (std::size_t i = 0; i < state.shapes.size(); i += 1) {
        rows.push_back(&state.shapes[i]);
    }
    std::sort(rows.begin(), rows.end(), [](const Shape *a, const Shape *b) {
        return a->id < b->id;
    });
    return rows;
}

void printShape(const Shape &shape) {
    std::cout << "SHAPE " << shape.id << " " << shape.kind << " " << shape.x
              << " " << shape.y << " " << shape.w << " " << shape.h
              << " " << shape.rot << " " << shape.skew << " " << shape.area << "\n";
}

bool cmdList(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 2 && toks.size() != 3) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    std::string kind;
    bool filtered = false;
    if (toks.size() == 3) {
        kind = toks[2];
        if (!validKind(kind)) {
            std::cout << "ERR ARG\n";
            return false;
        }
        filtered = true;
    }
    std::vector<const Shape *> rows;
    std::vector<const Shape *> all = byId(state);
    for (std::size_t i = 0; i < all.size(); i += 1) {
        if (!filtered || all[i]->kind == kind) {
            rows.push_back(all[i]);
        }
    }
    std::cout << "OK LIST " << rows.size() << "\n";
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        printShape(*rows[i]);
    }
    return true;
}

bool cmdFind(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    const std::string &id = toks[2];
    if (!validId(id)) {
        std::cout << "ERR ARG\n";
        return false;
    }
    int index = findIndex(state, id);
    if (index < 0) {
        std::cout << "ERR NOENT\n";
        return false;
    }
    std::cout << "OK FIND 1\n";
    printShape(state.shapes[static_cast<std::size_t>(index)]);
    return true;
}

bool cmdIntersect(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 6 && toks.size() != 7) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    ll x1 = 0;
    ll y1 = 0;
    ll x2 = 0;
    ll y2 = 0;
    if (!parseInteger(toks[2], x1) || !parseInteger(toks[3], y1) ||
        !parseInteger(toks[4], x2) || !parseInteger(toks[5], y2)) {
        std::cout << "ERR ARG\n";
        return false;
    }
    if (!inRange(x1, 0, 100000) || !inRange(y1, 0, 100000)) {
        std::cout << "ERR ARG\n";
        return false;
    }
    if (!inRange(x2, 0, 100000) || !inRange(y2, 0, 100000)) {
        std::cout << "ERR ARG\n";
        return false;
    }
    if (x1 > x2 || y1 > y2) {
        std::cout << "ERR ARG\n";
        return false;
    }
    std::string kind;
    bool filtered = false;
    if (toks.size() == 7) {
        kind = toks[6];
        if (!validKind(kind)) {
            std::cout << "ERR ARG\n";
            return false;
        }
        filtered = true;
    }
    std::vector<const Shape *> rows;
    std::vector<const Shape *> all = byId(state);
    for (std::size_t i = 0; i < all.size(); i += 1) {
        const Shape &shape = *all[i];
        if (filtered && shape.kind != kind) {
            continue;
        }
        if (shape.x <= x2 && shape.x + shape.w >= x1) {
            if (shape.y <= y2 && shape.y + shape.h >= y1) {
                rows.push_back(&shape);
            }
        }
    }
    std::cout << "OK INTERSECT " << rows.size() << "\n";
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        printShape(*rows[i]);
    }
    return true;
}

bool dispatchQuery(State &state, const std::vector<std::string> &toks) {
    if (toks.size() < 2) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    if (toks[1] == "LIST") {
        return cmdList(state, toks);
    }
    if (toks[1] == "FIND") {
        return cmdFind(state, toks);
    }
    if (toks[1] == "INTERSECT") {
        return cmdIntersect(state, toks);
    }
    std::cout << "ERR SYNTAX\n";
    return false;
}
