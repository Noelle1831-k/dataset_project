#include <iostream>

#include "app.hpp"

std::string query_status(const Event &event) {
    if (event.played) {
        return "PLAYED";
    }
    if (event.total_players >= event.capacity) {
        return "FULL";
    }
    return "OPEN";
}

std::vector<int> query_filter(const Store &state, const std::string &mode,
                              const std::string &text_arg, int date_arg) {
    std::vector<int> selected;
    for (std::size_t index = 0; index < state.events.size(); index += 1) {
        const Event &event = state.events[index];
        bool keep = mode == "ALL";
        if (mode == "SPORT") {
            keep = event.sport == text_arg;
        } else if (mode == "DATE") {
            keep = event.date == date_arg;
        } else if (mode == "LOC") {
            keep = event.location == text_arg;
        }
        if (keep) {
            selected.push_back(static_cast<int>(index));
        }
    }
    return selected;
}

void query_print_event(const Event &event) {
    std::string referee = event.referee;
    if (referee.empty()) {
        referee = "-";
    }
    std::cout << "EVENT " << event.id << " " << event.sport << " " << event.date
              << " " << event.location << " " << event.capacity << " "
              << event.team_ids.size() << " " << referee << " "
              << query_status(event) << " " << event.home_score << "-"
              << event.away_score << "\n";
}
