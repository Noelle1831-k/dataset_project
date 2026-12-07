#include "app.hpp"

std::vector<std::string> queryTeamScore(const State &state, const std::string &name) {
    std::vector<std::string> lines;
    int side = sideForName(state, name);
    if (side < 0) {
        lines.push_back("ERR QUERY_TEAM");
        return lines;
    }
    int total = teamScore(state, side);
    int count = teamEvents(state, side);
    lines.push_back("OK QUERY team=" + teamName(state, side) + " score=" + std::to_string(total) +
                    " events=" + std::to_string(count));
    return lines;
}

std::vector<std::string> queryLast(const State &state) {
    std::vector<std::string> lines;
    const Event *event = lastEvent(state);
    if (event == NULL) {
        lines.push_back("OK QUERY none");
        return lines;
    }
    lines.push_back("OK QUERY team=" + teamName(state, event->side) + " points=" +
                    std::to_string(event->points) + " tick=" + std::to_string(event->tick) +
                    " seq=" + std::to_string(event->seq));
    return lines;
}

std::vector<std::string> queryRange(const State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() < 3) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    int low = 0;
    int high = 0;
    bool okLow = parseBounded(args[1], 0, state.period, low);
    bool okHigh = parseBounded(args[2], 0, state.period, high);
    if (!okLow || !okHigh || low > high) {
        lines.push_back("ERR QUERY_RANGE");
        return lines;
    }
    std::vector<const Event *> hits;
    int total = 0;
    for (size_t index = 0; index < state.events.size(); index += 1) {
        const Event &event = state.events[index];
        if (event.tick < low || event.tick > high) {
            continue;
        }
        hits.push_back(&event);
        total += event.points;
    }
    lines.push_back("OK QUERY n=" + std::to_string(static_cast<int>(hits.size())) + " pts=" +
                    std::to_string(total));
    for (size_t index = 0; index < hits.size(); index += 1) {
        const Event *event = hits[index];
        lines.push_back("EV " + std::to_string(event->seq) + " " + teamName(state, event->side) + " " +
                        std::to_string(event->points) + " " + std::to_string(event->tick));
    }
    return lines;
}

std::vector<std::string> queryTotal(const State &state) {
    std::vector<std::string> lines;
    int home = teamScore(state, SIDE_HOME);
    int away = teamScore(state, SIDE_AWAY);
    lines.push_back("OK QUERY home=" + std::to_string(home) + " away=" + std::to_string(away) +
                    " diff=" + std::to_string(home - away));
    return lines;
}

std::vector<std::string> handleQuery(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    if (tokens.size() < 2) {
        lines.push_back("ERR QUERY_ARGS");
        return lines;
    }
    std::string what = upperText(tokens[1]);
    std::vector<std::string> rest(tokens.begin() + 2, tokens.end());
    if (what == "SCORE") {
        if (rest.size() != 1) {
            lines.push_back("ERR QUERY_ARGS");
            return lines;
        }
        return queryTeamScore(state, rest[0]);
    }
    if (what == "LAST") {
        if (!rest.empty()) {
            lines.push_back("ERR QUERY_ARGS");
            return lines;
        }
        return queryLast(state);
    }
    if (what == "RANGE") {
        return queryRange(state, tokens);
    }
    if (what == "TOTAL") {
        if (!rest.empty()) {
            lines.push_back("ERR QUERY_ARGS");
            return lines;
        }
        return queryTotal(state);
    }
    lines.push_back("ERR QUERY_ARGS");
    return lines;
}
