#include "../src/app.hpp"

static bool rank_less(const Car &left, const Car &right) {
    int cat_left = 1;
    int cat_right = 1;
    if (left.busted) {
        cat_left = 2;
    } else if (left.finished) {
        cat_left = 0;
    }
    if (right.busted) {
        cat_right = 2;
    } else if (right.finished) {
        cat_right = 0;
    }
    if (cat_left != cat_right) {
        return cat_left < cat_right;
    }
    if (cat_left == 0) {
        if (left.order != right.order) {
            return left.order < right.order;
        }
        return left.cid < right.cid;
    }
    if (cat_left == 1) {
        if (left.pos != right.pos) {
            return left.pos > right.pos;
        }
        if (left.heat != right.heat) {
            return left.heat < right.heat;
        }
        return left.cid < right.cid;
    }
    return left.cid < right.cid;
}

Result handle_rank(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    int limit = -1;
    if (parts.size() == 2) {
        const std::string &text = parts[1];
        if (text.empty() || text.size() > 2) {
            return fail("ERR ARG");
        }
        int value = 0;
        for (std::size_t i = 0; i < text.size(); i += 1) {
            if (text[i] < '0' || text[i] > '9') {
                return fail("ERR ARG");
            }
            value = value * 10 + (text[i] - '0');
        }
        if (value < 1 || value > 32) {
            return fail("ERR ARG");
        }
        limit = value;
    } else if (parts.size() != 1) {
        return fail("ERR ARG");
    }
    std::vector<Car> roster = race.cars;
    std::sort(roster.begin(), roster.end(), rank_less);
    if (limit >= 0 && limit < static_cast<int>(roster.size())) {
        roster.resize(static_cast<std::size_t>(limit));
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(roster.size()));
    for (std::size_t i = 0; i < roster.size(); i += 1) {
        const Car &car = roster[i];
        std::string line = "CAR " + std::to_string(i + 1) + " " +
            std::to_string(car.cid) + " " + car.name + " " +
            std::to_string(car.pos) + " " + std::to_string(car.heat) + " " +
            std::to_string(car.fuel) + " " + car.status();
        lines.push_back(line);
    }
    return ok(lines);
}
