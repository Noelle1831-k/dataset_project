#include "app.hpp"

#include <algorithm>

namespace query {

bool compareOrder(const Race &a, const Race &b) {
    if (a.time != b.time) {
        return a.time < b.time;
    }
    return a.seq < b.seq;
}

std::vector<const Race *> collect(const Engine &engine, const std::string &trackId, ll minScore) {
    std::vector<const Race *> rows;
    for (size_t i = 0; i < engine.races.size(); i += 1) {
        const Race &race = engine.races[i];
        if (race.track != trackId) {
            continue;
        }
        if (race.score < minScore) {
            continue;
        }
        rows.push_back(&race);
    }
    std::sort(rows.begin(), rows.end(), [](const Race *a, const Race *b) {
        return compareOrder(*a, *b);
    });
    return rows;
}

std::string formatRow(const Race &race) {
    return race.id + " " + race.car + " " + race.track + " " +
           std::to_string(race.time) + " " + std::to_string(race.score) + " " +
           std::to_string(race.gears.size());
}

std::vector<std::string> listCommand(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() < 3) {
        throw parser::CliError{"BAD_ARG"};
    }
    if (tokens.size() > 4) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
    std::string trackId = parser::requireId(tokens[1], "BAD_ID");
    if (store::findTrackIndex(engine, trackId) < 0) {
        throw parser::CliError{"NO_TRACK"};
    }
    ll minScore = 0;
    if (tokens.size() == 4) {
        minScore = parser::parseIntStrict(tokens[3], 0, 1000000, "BAD_ARG");
    }
    std::vector<const Race *> rows = collect(engine, trackId, minScore);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(formatRow(*rows[i]));
    }
    return lines;
}

}  // namespace query
