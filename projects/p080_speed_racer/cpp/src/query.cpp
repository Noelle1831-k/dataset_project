#include "app.hpp"

static bool car_order(const Car *left, const Car *right) {
    return left->cid < right->cid;
}

std::string car_line(const Car &car) {
    std::ostringstream out;
    out << "CAR " << car.cid << " " << car.hp << " " << car.mass << " " << car.grip
        << " " << MODE_NAMES[car.mode] << " " << car.tuned;
    return out.str();
}

static std::vector<std::string> query_car(const State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    const Car *car = state.find_car(args[0]);
    if (car == NULL) {
        return {"ERR NO_CAR"};
    }
    return {car_line(*car)};
}

static std::vector<std::string> query_races(const State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    const Car *car = state.find_car(args[0]);
    if (car == NULL) {
        return {"ERR NO_CAR"};
    }
    std::vector<Race> rows = races_for(state, car->cid);
    std::sort(rows.begin(), rows.end(), [](const Race &left, const Race &right) {
        return left.rid < right.rid;
    });
    std::ostringstream head;
    head << "RACES " << rows.size();
    std::vector<std::string> lines;
    lines.push_back(head.str());
    for (size_t i = 0; i < rows.size(); i += 1) {
        std::ostringstream out;
        out << "RACE " << rows[i].rid << " " << TRACK_NAMES[rows[i].track] << " "
            << rows[i].ticks << " " << rows[i].laps << " " << rows[i].total;
        lines.push_back(out.str());
    }
    return lines;
}

static std::vector<std::string> query_score(const State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    const Car *car = state.find_car(args[0]);
    if (car == NULL) {
        return {"ERR NO_CAR"};
    }
    const Race *race = best_race(state, car->cid);
    if (race == NULL) {
        return {"ERR NO_DATA"};
    }
    long long score = race_score(race->total, car->mass);
    std::ostringstream out;
    out << "SCORE " << car->cid << " " << score << " " << race->total;
    return {out.str()};
}

std::vector<std::string> cmd_query(const State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    std::string verb = to_upper(args[0]);
    if (verb == "CARS") {
        if (args.size() != 1) {
            return {"ERR ARGS"};
        }
        std::vector<const Car *> order;
        for (size_t i = 0; i < state.cars.size(); i += 1) {
            order.push_back(&state.cars[i]);
        }
        std::sort(order.begin(), order.end(), car_order);
        std::ostringstream head;
        head << "CARS " << order.size();
        std::vector<std::string> lines;
        lines.push_back(head.str());
        for (size_t i = 0; i < order.size(); i += 1) {
            lines.push_back(car_line(*order[i]));
        }
        return lines;
    }
    std::vector<std::string> rest(args.begin() + 1, args.end());
    if (verb == "CAR") {
        return query_car(state, rest);
    }
    if (verb == "RACES") {
        return query_races(state, rest);
    }
    if (verb == "SCORE") {
        return query_score(state, rest);
    }
    return {"ERR SYNTAX"};
}
