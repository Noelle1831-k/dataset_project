#include "../src/app.hpp"

Result handle_init(Race &race, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return fail("ERR ARG");
    }
    int track = 0;
    int fuel = 0;
    int limit = 0;
    bool good_track = parse_int(parts[1], 1, 100000, track);
    bool good_fuel = parse_int(parts[2], 0, 100000, fuel);
    bool good_limit = parse_int(parts[3], 1, 100000, limit);
    if (!good_track || !good_fuel || !good_limit) {
        return fail("ERR ARG");
    }
    race.reset(track, fuel, limit);
    std::vector<std::string> lines;
    lines.push_back("OK INIT " + std::to_string(track) + " " +
        std::to_string(fuel) + " " + std::to_string(limit));
    return ok(lines);
}

Result handle_add(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 6) {
        return fail("ERR ARG");
    }
    int cid = 0;
    int speed = 0;
    int handling = 0;
    int nitro = 0;
    bool good_id = parse_int(parts[1], 1, 100000, cid);
    bool good_name = parse_name(parts[2]);
    bool good_speed = parse_int(parts[3], 1, 100, speed);
    bool good_handling = parse_int(parts[4], 1, 100, handling);
    bool good_nitro = parse_int(parts[5], 0, 10, nitro);
    if (!good_id || !good_name || !good_speed || !good_handling || !good_nitro) {
        return fail("ERR ARG");
    }
    if (race.find(cid) != NULL) {
        return fail("ERR DUPLICATE");
    }
    if (race.full()) {
        return fail("ERR LIMIT");
    }
    Car car(cid, parts[2], speed, handling, nitro, race.start_fuel);
    race.add_car(car);
    race.actions += 1;
    std::vector<std::string> lines;
    lines.push_back("OK ADD " + std::to_string(cid));
    return ok(lines);
}

Result handle_move(Race &race, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 4) {
        return fail("ERR ARG");
    }
    int cid = 0;
    int delta = 0;
    int boost = 0;
    bool good_id = parse_int(parts[1], 1, 100000, cid);
    bool good_delta = parse_int(parts[2], 1, 50, delta);
    bool good_boost = parse_flag(parts[3], boost);
    if (!good_id || !good_delta || !good_boost) {
        return fail("ERR ARG");
    }
    Car *car = race.find(cid);
    if (car == NULL) {
        return fail("ERR NOTFOUND");
    }
    if (car->busted) {
        return fail("ERR BUSTED");
    }
    if (car->finished) {
        return fail("ERR FINISHED");
    }
    if (boost > car->nitro) {
        return fail("ERR NITRO");
    }
    int step = delta;
    if (boost == 1) {
        step = (delta * 3) / 2;
    }
    int cost = step;
    if (car->fuel < cost) {
        return fail("ERR FUEL");
    }
    car->fuel -= cost;
    car->nitro -= boost;
    race.nitro_used += boost;
    car->pos += step;
    car->heat += delta / 2;
    if (boost == 1) {
        car->heat += 7;
    }
    race.tick += 1;
    race.actions += 1;
    std::vector<std::string> lines;
    lines.push_back("OK MOVE " + std::to_string(cid) + " " +
        std::to_string(car->pos) + " " + std::to_string(car->heat) + " " +
        std::to_string(car->fuel));
    if (car->pos >= race.track_len) {
        car->pos = race.track_len;
        if (!car->finished) {
            car->finished = true;
            race.finish_counter += 1;
            car->order = race.finish_counter;
            lines.push_back("FINISH " + std::to_string(cid) + " " +
                std::to_string(car->order));
        }
    }
    if (car->heat > race.heat_limit) {
        if (!car->busted) {
            car->busted = true;
            lines.push_back("BUSTED " + std::to_string(cid));
        }
    }
    return ok(lines);
}
