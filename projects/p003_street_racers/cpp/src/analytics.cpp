#include "../src/app.hpp"

int score_of(const Car &car) {
    int value = car.pos * 100 + car.speed * 7 + car.handling * 5;
    value += car.nitro * 30 - car.heat * 3 - car.fuel;
    if (car.busted) {
        value -= 500;
    }
    return value;
}

int median_of(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t n = values.size();
    if (n % 2 == 1) {
        return values[n / 2];
    }
    int lower = values[n / 2 - 1];
    int upper = values[n / 2];
    return (lower + upper) / 2;
}

Result handle_stats(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 1) {
        return fail("ERR ARG");
    }
    int total = 0;
    int active = 0;
    int finished = 0;
    int busted = 0;
    int top = 0;
    std::vector<int> positions;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        const Car &car = race.cars[i];
        total += car.pos;
        positions.push_back(car.pos);
        if (car.pos > top) {
            top = car.pos;
        }
        if (car.busted) {
            busted += 1;
        } else if (car.finished) {
            finished += 1;
        } else {
            active += 1;
        }
    }
    int count = static_cast<int>(race.cars.size());
    int mean = count > 0 ? total / count : 0;
    int median = median_of(positions);
    std::string line = "STATS cars=" + std::to_string(count) +
        " active=" + std::to_string(active) +
        " finished=" + std::to_string(finished) +
        " busted=" + std::to_string(busted) +
        " total_pos=" + std::to_string(total) +
        " mean_pos=" + std::to_string(mean) +
        " median_pos=" + std::to_string(median) +
        " top_pos=" + std::to_string(top) +
        " nitro_used=" + std::to_string(race.nitro_used) +
        " actions=" + std::to_string(race.actions);
    std::vector<std::string> lines;
    lines.push_back(line);
    return ok(lines);
}

Result handle_eval(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 2) {
        return fail("ERR ARG");
    }
    int cid = 0;
    if (!parse_int(parts[1], 1, 100000, cid)) {
        return fail("ERR ARG");
    }
    const Car *car = race.find(cid);
    if (car == NULL) {
        return fail("ERR NOTFOUND");
    }
    std::vector<std::string> lines;
    lines.push_back("EVAL " + std::to_string(cid) + " " +
        std::to_string(score_of(*car)));
    return ok(lines);
}
