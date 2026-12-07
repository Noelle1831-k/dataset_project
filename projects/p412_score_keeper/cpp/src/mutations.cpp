#include "app.hpp"

int parseSide(const std::string &text) {
    std::string folded = upperText(text);
    if (folded == "HOME") {
        return SIDE_HOME;
    }
    if (folded == "AWAY") {
        return SIDE_AWAY;
    }
    return -1;
}

std::vector<std::string> handleInit(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR INIT_ARGS");
        return lines;
    }
    if (state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    int period = 0;
    bool okPeriod = parseBounded(args[2], 1, 100000, period);
    if (!validName(args[0]) || !validName(args[1]) || !okPeriod) {
        lines.push_back("ERR INIT_RANGE");
        return lines;
    }
    if (sameName(args[0], args[1])) {
        lines.push_back("ERR INIT_RANGE");
        return lines;
    }
    activateState(state, args[0], args[1], period);
    lines.push_back("OK MATCH home=" + args[0] + " away=" + args[1] + " period=" + std::to_string(period));
    return lines;
}

std::vector<std::string> handleTeam(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() < 2) {
        lines.push_back("ERR TEAM_ARGS");
        return lines;
    }
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    int side = parseSide(args[0]);
    if (side < 0) {
        lines.push_back("ERR TEAM_ARGS");
        return lines;
    }
    if (!validName(args[1])) {
        lines.push_back("ERR TEAM_RANGE");
        return lines;
    }
    std::string other = teamName(state, 1 - side);
    if (sameName(args[1], other)) {
        lines.push_back("ERR TEAM_DUP");
        return lines;
    }
    renameTeam(state, side, args[1]);
    std::string label = side == SIDE_HOME ? "HOME" : "AWAY";
    lines.push_back("OK TEAM side=" + label + " name=" + args[1]);
    return lines;
}

std::vector<std::string> handleScore(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() < 3) {
        lines.push_back("ERR SCORE_ARGS");
        return lines;
    }
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    int side = sideForName(state, args[0]);
    if (side < 0) {
        lines.push_back("ERR SCORE_TEAM");
        return lines;
    }
    int points = 0;
    if (!parseBounded(args[1], 0, 1000, points)) {
        lines.push_back("ERR SCORE_POINTS");
        return lines;
    }
    int tick = 0;
    if (!parseBounded(args[2], 0, state.period, tick) || tick <= state.tick) {
        lines.push_back("ERR SCORE_TICK");
        return lines;
    }
    Event event = appendEvent(state, side, points, tick);
    int total = teamScore(state, side);
    lines.push_back("OK SCORE seq=" + std::to_string(event.seq) + " team=" + teamName(state, side) +
                    " total=" + std::to_string(total) + " tick=" + std::to_string(tick));
    return lines;
}
