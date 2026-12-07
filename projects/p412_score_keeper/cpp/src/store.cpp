#include "app.hpp"

State newState() {
    State state;
    state.active = false;
    state.home = "";
    state.away = "";
    state.period = 0;
    state.seq = 0;
    state.tick = 0;
    state.undone = 0;
    return state;
}

void activateState(State &state, const std::string &home, const std::string &away, int period) {
    state.active = true;
    state.home = home;
    state.away = away;
    state.period = period;
    state.seq = 0;
    state.tick = 0;
    state.undone = 0;
    state.events.clear();
}

std::string teamName(const State &state, int side) {
    if (side == SIDE_HOME) {
        return state.home;
    }
    return state.away;
}

int sideForName(const State &state, const std::string &name) {
    if (!state.active) {
        return -1;
    }
    std::string folded = upperText(name);
    if (folded == upperText(state.home)) {
        return SIDE_HOME;
    }
    if (folded == upperText(state.away)) {
        return SIDE_AWAY;
    }
    return -1;
}

void renameTeam(State &state, int side, const std::string &name) {
    if (side == SIDE_HOME) {
        state.home = name;
    } else {
        state.away = name;
    }
}

Event appendEvent(State &state, int side, int points, int tick) {
    state.seq += 1;
    Event event;
    event.seq = state.seq;
    event.side = side;
    event.points = points;
    event.tick = tick;
    state.events.push_back(event);
    state.tick = tick;
    return event;
}

int undoEvents(State &state, int count) {
    int removed = 0;
    while (removed < count && !state.events.empty()) {
        state.events.pop_back();
        removed += 1;
    }
    state.undone += removed;
    if (!state.events.empty()) {
        state.tick = state.events.back().tick;
    } else {
        state.tick = 0;
    }
    return removed;
}

int teamScore(const State &state, int side) {
    int total = 0;
    for (size_t index = 0; index < state.events.size(); index += 1) {
        if (state.events[index].side == side) {
            total += state.events[index].points;
        }
    }
    return total;
}

int teamEvents(const State &state, int side) {
    int count = 0;
    for (size_t index = 0; index < state.events.size(); index += 1) {
        if (state.events[index].side == side) {
            count += 1;
        }
    }
    return count;
}

const Event *lastEvent(const State &state) {
    if (state.events.empty()) {
        return NULL;
    }
    return &state.events.back();
}

int totalPoints(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.events.size(); index += 1) {
        total += state.events[index].points;
    }
    return total;
}

std::vector<TeamRow> scoreTable(const State &state) {
    std::vector<TeamRow> rows;
    for (int side = SIDE_HOME; side <= SIDE_AWAY; side += 1) {
        TeamRow row;
        row.name = teamName(state, side);
        row.score = teamScore(state, side);
        row.events = teamEvents(state, side);
        rows.push_back(row);
    }
    return rows;
}
