#include "../src/app.hpp"

static bool match_car(const Car &car, const std::string &status) {
    if (status == "ANY") {
        return true;
    }
    return car.status() == status;
}

static bool by_cid(const Car &left, const Car &right) {
    return left.cid < right.cid;
}

static std::string format_car(const Car &car) {
    return "CAR " + std::to_string(car.cid) + " " + car.name + " " +
        std::to_string(car.pos) + " " + car.status();
}

Result handle_query(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 3 && parts.size() != 4) {
        return fail("ERR ARG");
    }
    int lo = 0;
    int hi = 0;
    bool good_lo = parse_int(parts[1], 0, race.track_len, lo);
    bool good_hi = parse_int(parts[2], 0, race.track_len, hi);
    std::string status = "ANY";
    if (parts.size() == 4) {
        if (!parse_status(parts[3], status)) {
            return fail("ERR ARG");
        }
    }
    if (!good_lo || !good_hi) {
        return fail("ERR ARG");
    }
    if (lo > hi) {
        return fail("ERR RANGE");
    }
    std::vector<Car> hits;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        const Car &car = race.cars[i];
        if (car.pos < lo || car.pos > hi) {
            continue;
        }
        if (!match_car(car, status)) {
            continue;
        }
        hits.push_back(car);
    }
    std::sort(hits.begin(), hits.end(), by_cid);
    std::vector<std::string> lines;
    lines.push_back("QUERY " + std::to_string(hits.size()));
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(format_car(hits[i]));
    }
    return ok(lines);
}
