#include "../src/app.hpp"
#include <iostream>

std::string describe_state(const Race &race, const History &hist) {
    std::string line = "STATE track=" + std::to_string(race.track_len) +
        " cars=" + std::to_string(race.cars.size()) +
        " tick=" + std::to_string(race.tick) +
        " actions=" + std::to_string(race.actions) +
        " undo=" + std::to_string(hist.size()) +
        " heat_limit=" + std::to_string(race.heat_limit);
    return line;
}

static Result run_mutation(Race &race, History &hist, Result (*handler)
    (Race &, const std::vector<std::string> &), const std::vector<std::string> &parts) {
    hist.record(race);
    Result result = handler(race, parts);
    if (!result.err.empty()) {
        hist.discard();
    }
    return result;
}

Result dispatch(Race &race, History &hist, const std::vector<std::string> &parts) {
    const std::string &cmd = parts[0];
    if (cmd == "INIT") {
        Result result = handle_init(race, parts);
        if (result.err.empty()) {
            hist.clear();
        }
        return result;
    }
    if (cmd == "ADD") {
        return run_mutation(race, hist, handle_add, parts);
    }
    if (cmd == "MOVE") {
        return run_mutation(race, hist, handle_move, parts);
    }
    if (cmd == "UNDO") {
        return handle_undo(race, hist, parts);
    }
    if (cmd == "RANK") {
        return handle_rank(race, parts);
    }
    if (cmd == "QUERY") {
        return handle_query(race, parts);
    }
    if (cmd == "EVAL") {
        return handle_eval(race, parts);
    }
    if (cmd == "STATS") {
        return handle_stats(race, parts);
    }
    if (cmd == "STATE") {
        if (!race.initialized) {
            return fail("ERR STATE");
        }
        if (parts.size() != 1) {
            return fail("ERR ARG");
        }
        std::vector<std::string> lines;
        lines.push_back(describe_state(race, hist));
        return ok(lines);
    }
    return fail("ERR CMD");
}

int main() {
    Race race;
    History hist;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> parts = tokenize(raw);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        Result result = dispatch(race, hist, parts);
        if (!result.err.empty()) {
            std::cout << result.err << "\n";
            continue;
        }
        for (std::size_t i = 0; i < result.lines.size(); i += 1) {
            std::cout << result.lines[i] << "\n";
        }
    }
    return 0;
}
