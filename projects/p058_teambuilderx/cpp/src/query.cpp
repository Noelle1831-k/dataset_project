#include "app.hpp"

std::string team_line(State &state, const Team &team) {
    return "TEAM " + team.id + " " + team.name + " " + team.sport + " " +
           std::to_string(team.budget) + " " +
           std::to_string(team.player_count) + " " +
           std::to_string(team.wins) + " " + std::to_string(team.draws) +
           " " + std::to_string(team.losses) + " " +
           std::to_string(team_points(team)) + " " +
           std::to_string(team_power(state, team));
}

std::string player_line(const Player &player) {
    return "PLAYER " + player.id + " " + player.name + " " + player.team_id +
           " " + player.position + " " + std::to_string(player.rating) + " " +
           std::to_string(player.salary) + " " +
           std::to_string(player.training) + " " +
           std::to_string(player.apps);
}

static std::string query_team(State &state, const std::string &team_id) {
    if (!valid_id(team_id)) {
        return "ERR LIMIT";
    }
    Team *team = find_team(state, team_id);
    if (team == nullptr) {
        return "ERR TEAM_NOT_FOUND";
    }
    std::vector<Player *> roster = active_roster(state, *team);
    std::sort(roster.begin(), roster.end(),
              [](const Player *left, const Player *right) {
        if (left->rating != right->rating) {
            return left->rating > right->rating;
        }
        return left->id < right->id;
    });
    std::string output = team_line(state, *team);
    for (std::size_t index = 0; index < roster.size(); ++index) {
        output += "\n" + player_line(*roster[index]);
    }
    return output;
}

static std::string query_player(State &state, const std::string &player_id) {
    if (!valid_id(player_id)) {
        return "ERR LIMIT";
    }
    Player *player = find_player(state, player_id);
    if (player == nullptr) {
        return "ERR PLAYER_NOT_FOUND";
    }
    return player_line(*player);
}

static std::string query_stats(State &state, const std::string &team_id) {
    if (!valid_id(team_id)) {
        return "ERR LIMIT";
    }
    Team *team = find_team(state, team_id);
    if (team == nullptr) {
        return "ERR TEAM_NOT_FOUND";
    }
    TeamStats stats = team_stats(state, *team);
    return "STATS " + team->id + " " + std::to_string(stats.players) + " " +
           std::to_string(stats.payroll) + " " +
           std::to_string(stats.average) + " " +
           std::to_string(stats.median) + " " +
           std::to_string(stats.maximum) + " " +
           std::to_string(stats.goals_for) + " " +
           std::to_string(stats.goals_against) + " " +
           std::to_string(stats.win_bp) + " " +
           std::to_string(stats.power);
}

static std::string query_rank(State &state, const std::string &sport,
                              const std::string &raw_limit) {
    if (!valid_sport(sport)) {
        return "ERR LIMIT";
    }
    long long limit_value = 0;
    if (!parse_integer(raw_limit, limit_value)) {
        return "ERR SYNTAX";
    }
    if (limit_value < 1 || limit_value > 100) {
        return "ERR VALUE";
    }
    std::vector<RankRow> rows = ranking_rows(
        state, sport, static_cast<int>(limit_value)
    );
    if (rows.empty()) {
        return "RANK 0";
    }
    std::string output;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        const Team &team = *rows[index].team;
        if (index > 0) {
            output += "\n";
        }
        output += "R " + std::to_string(rows[index].position) + " " +
                  team.id + " " + std::to_string(rows[index].points) + " " +
                  std::to_string(team.wins) + " " +
                  std::to_string(team.draws) + " " +
                  std::to_string(team.losses) + " " +
                  std::to_string(rows[index].power);
    }
    return output;
}

std::string cmd_query(State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return "ERR SYNTAX";
    }
    const std::string &kind = args[0];
    if (kind == "TEAM") {
        if (args.size() != 2) {
            return "ERR SYNTAX";
        }
        return query_team(state, args[1]);
    }
    if (kind == "PLAYER") {
        if (args.size() != 2) {
            return "ERR SYNTAX";
        }
        return query_player(state, args[1]);
    }
    if (kind == "STATS") {
        if (args.size() != 2) {
            return "ERR SYNTAX";
        }
        return query_stats(state, args[1]);
    }
    if (kind == "RANK") {
        if (args.size() != 3) {
            return "ERR SYNTAX";
        }
        return query_rank(state, args[1], args[2]);
    }
    return "ERR SYNTAX";
}
