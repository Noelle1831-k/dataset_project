#include "app.hpp"

State create_state() {
    return State();
}

Team *find_team(State &state, const std::string &team_id) {
    for (std::size_t index = 0; index < state.teams.size(); ++index) {
        if (state.teams[index].id == team_id) {
            return &state.teams[index];
        }
    }
    return nullptr;
}

Player *find_player(State &state, const std::string &player_id) {
    for (std::size_t index = 0; index < state.players.size(); ++index) {
        Player &player = state.players[index];
        if (player.active && player.id == player_id) {
            return &player;
        }
    }
    return nullptr;
}

Player *find_player_any(State &state, const std::string &player_id) {
    for (std::size_t index = state.players.size(); index > 0; --index) {
        Player &player = state.players[index - 1];
        if (player.id == player_id) {
            return &player;
        }
    }
    return nullptr;
}

std::vector<Player *> active_roster(State &state, const Team &team) {
    std::vector<Player *> roster;
    for (std::size_t index = 0; index < state.players.size(); ++index) {
        Player &player = state.players[index];
        if (player.active && player.team_id == team.id) {
            roster.push_back(&player);
        }
    }
    return roster;
}

long long team_power(State &state, const Team &team) {
    long long total = 0;
    std::vector<Player *> roster = active_roster(state, team);
    for (std::size_t index = 0; index < roster.size(); ++index) {
        Player *player = roster[index];
        total += player->rating + position_bonus(player->position);
    }
    return total;
}

int team_points(const Team &team) {
    return team.wins * 3 + team.draws;
}

Team new_team(const std::string &id, const std::string &name,
              const std::string &sport, long long budget) {
    Team team;
    team.id = id;
    team.name = name;
    team.sport = sport;
    team.budget = budget;
    return team;
}

Player new_player(const std::string &id, const std::string &name,
                  const std::string &team_id, const std::string &position,
                  long long salary, int rating) {
    Player player;
    player.id = id;
    player.name = name;
    player.team_id = team_id;
    player.position = position;
    player.salary = salary;
    player.rating = rating;
    return player;
}

bool remove_team(State &state, const std::string &team_id) {
    for (std::size_t index = 0; index < state.teams.size(); ++index) {
        if (state.teams[index].id == team_id) {
            state.teams.erase(state.teams.begin() +
                              static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}
