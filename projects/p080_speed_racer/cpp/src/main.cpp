#include "app.hpp"

#include <iostream>

std::vector<std::string> cmd_stats(const State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        GlobalStats stats = global_stats(state);
        std::ostringstream out;
        out << "STATS cars=" << stats.cars << " races=" << stats.count
            << " total=" << stats.total << " avg=" << stats.avg << " best=" << stats.best;
        return {out.str()};
    }
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    const Car *car = state.find_car(args[0]);
    if (car == NULL) {
        return {"ERR NO_CAR"};
    }
    CarStats stats = car_stats(state, car->cid);
    std::ostringstream out;
    out << "STATS " << car->cid << " races=" << stats.count << " total=" << stats.total
        << " avg=" << stats.avg << " best=" << stats.best;
    return {out.str()};
}

std::vector<std::string> handle(State &state, History &hist, const std::string &line, bool &stop) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    std::string cmd = to_upper(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "QUIT") {
        stop = true;
        return {};
    }
    if (cmd == "INIT") {
        if (args.size() != 1) {
            return {"ERR ARGS"};
        }
        if (!valid_id(args[0])) {
            return {"ERR DOMAIN"};
        }
        hist.clear();
        state.reset(args[0]);
        state.initialized = true;
        return {"OK " + args[0]};
    }
    if (!state.initialized) {
        return {"ERR NO_INIT"};
    }
    if (cmd == "ADD_CAR") {
        return {cmd_add_car(state, hist, args)};
    }
    if (cmd == "TUNE") {
        return {cmd_tune(state, hist, args)};
    }
    if (cmd == "RACE") {
        return {cmd_race(state, hist, args)};
    }
    if (cmd == "WEATHER") {
        return {cmd_weather(state, hist, args)};
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return {"ERR ARGS"};
        }
        if (!hist.can_undo()) {
            return {"ERR EMPTY_HISTORY"};
        }
        hist.undo(state);
        return {"OK " + std::to_string(hist.depth())};
    }
    if (cmd == "RANK") {
        return cmd_rank(state, args);
    }
    if (cmd == "QUERY") {
        return cmd_query(state, args);
    }
    if (cmd == "STATS") {
        return cmd_stats(state, args);
    }
    return {"ERR SYNTAX"};
}

int run() {
    State state;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        bool stop = false;
        std::vector<std::string> out = handle(state, hist, line, stop);
        if (stop) {
            break;
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run();
}
