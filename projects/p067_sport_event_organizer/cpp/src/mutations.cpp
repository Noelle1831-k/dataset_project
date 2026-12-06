#include "app.hpp"

std::string mut_add(Store &state, int event_id, const std::string &sport, int date,
                    const std::string &location, int capacity) {
    if (store_get(state, event_id) != nullptr) {
        return "DUP";
    }
    if (!store_add(state, event_id, sport, date, location, capacity)) {
        return "CAPACITY";
    }
    return "";
}

std::string mut_register(Store &state, int event_id, int team_id, int players) {
    Event *event = store_get(state, event_id);
    if (event == nullptr) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (store_team_index(*event, team_id) >= 0) {
        return "DUP";
    }
    if (event->team_ids.size() >= static_cast<std::size_t>(MAX_TEAMS)) {
        return "CAPACITY";
    }
    if (event->total_players + players > event->capacity) {
        return "CAPACITY";
    }
    store_add_team(*event, team_id, players);
    return "";
}

std::string mut_assign(Store &state, int event_id, const std::string &referee) {
    Event *event = store_get(state, event_id);
    if (event == nullptr) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (!event->referee.empty()) {
        return "CONFLICT";
    }
    event->referee = referee;
    return "";
}

std::string mut_result(Store &state, int event_id, int home_score, int away_score) {
    Event *event = store_get(state, event_id);
    if (event == nullptr) {
        return "NOT_FOUND";
    }
    if (event->played) {
        return "STATE";
    }
    if (event->team_ids.size() < 2 || event->referee.empty()) {
        return "STATE";
    }
    event->played = 1;
    event->home_score = home_score;
    event->away_score = away_score;
    return "";
}

std::string mut_remove(Store &state, int event_id, Event &snapshot) {
    Event *event = store_get(state, event_id);
    if (event == nullptr) {
        return "NOT_FOUND";
    }
    snapshot = *event;
    store_remove(state, event_id);
    return "";
}
