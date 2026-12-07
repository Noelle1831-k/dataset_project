#include "app.hpp"

#include <algorithm>

namespace ranking {

bool compareRank(const Race &a, const Race &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.time != b.time) {
        return a.time < b.time;
    }
    return a.seq < b.seq;
}

std::vector<std::string> topCommand(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        throw parser::CliError{"NO_ARGS"};
    }
    if (tokens.size() > 2) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
    ll k = parser::parseIntStrict(tokens[1], 1, 50, "BAD_ARG");
    std::vector<Race> rows = engine.races;
    std::sort(rows.begin(), rows.end(), compareRank);
    ll limit = k;
    if (limit > static_cast<ll>(rows.size())) {
        limit = static_cast<ll>(rows.size());
    }
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(limit));
    for (ll i = 0; i < limit; i += 1) {
        const Race &race = rows[static_cast<size_t>(i)];
        lines.push_back(std::to_string(i + 1) + " " + race.id + " " + race.car + " " +
                        race.track + " " + std::to_string(race.time) + " " +
                        std::to_string(race.score));
    }
    return lines;
}

}  // namespace ranking
