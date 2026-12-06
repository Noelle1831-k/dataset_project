#include "app.hpp"

void store_reset(Store &state) {
    state.events.clear();
}

int store_find_index(const Store &state, int event_id) {
    for (std::size_t index = 0; index < state.events.size(); index += 1) {
        if (state.events[index].id == event_id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Event *store_get(Store &state, int event_id) {
    int index = store_find_index(state, event_id);
    if (index < 0) {
        return nullptr;
    }
    return &state.events[static_cast<std::size_t>(index)];
}

bool store_add(Store &state, int event_id, const std::string &sport, int date,
               const std::string &location, int capacity) {
    if (state.events.size() >= static_cast<std::size_t>(MAX_EVENTS)) {
        return false;
    }
    Event event;
    event.id = event_id;
    event.sport = sport;
    event.date = date;
    event.location = location;
    event.capacity = capacity;
    event.total_players = 0;
    event.referee = "";
    event.played = 0;
    event.home_score = 0;
    event.away_score = 0;
    state.events.push_back(event);
    return true;
}

bool store_remove(Store &state, int event_id) {
    int index = store_find_index(state, event_id);
    if (index < 0) {
        return false;
    }
    state.events.erase(state.events.begin() + index);
    return true;
}

bool store_restore(Store &state, const Event &snapshot) {
    if (state.events.size() >= static_cast<std::size_t>(MAX_EVENTS)) {
        return false;
    }
    state.events.push_back(snapshot);
    return true;
}

int store_team_index(const Event &event, int team_id) {
    for (std::size_t index = 0; index < event.team_ids.size(); index += 1) {
        if (event.team_ids[index] == team_id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool store_add_team(Event &event, int team_id, int players) {
    if (event.team_ids.size() >= static_cast<std::size_t>(MAX_TEAMS)) {
        return false;
    }
    event.team_ids.push_back(team_id);
    event.total_players += players;
    return true;
}

bool store_remove_team(Event &event, int team_id, int players) {
    int index = store_team_index(event, team_id);
    if (index < 0) {
        return false;
    }
    event.team_ids.erase(event.team_ids.begin() + index);
    event.total_players -= players;
    return true;
}
