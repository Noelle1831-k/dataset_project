#include <iostream>

#include "app.hpp"

void analytics_print_stats(const Store &state) {
    int total_teams = 0;
    int total_players = 0;
    int referees = 0;
    int played = 0;
    for (const Event &event : state.events) {
        total_teams += static_cast<int>(event.team_ids.size());
        total_players += event.total_players;
        if (!event.referee.empty()) {
            referees += 1;
        }
        if (event.played) {
            played += 1;
        }
    }
    int average_players = 0;
    if (total_teams > 0) {
        average_players = total_players / total_teams;
    }
    int top_id = rank_top_played(state);
    std::string top = top_id == 0 ? "NONE" : std::to_string(top_id);
    std::cout << "STATS events=" << state.events.size()
              << " teams=" << total_teams << " players=" << total_players
              << " referees=" << referees << " played=" << played
              << " avg_players=" << average_players << " top=" << top << "\n";
}
