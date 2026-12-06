#include "app.hpp"

static std::string error(const std::string &code) {
    return "ERR " + code;
}

std::string cmd_init(State &state, History &history,
                     const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return error("SYNTAX");
    }
    const std::string &team_id = args[0];
    const std::string &name = args[1];
    const std::string &sport = args[2];
    if (!valid_id(team_id) || !valid_name(name) || !valid_sport(sport)) {
        return error("LIMIT");
    }
    long long budget = 0;
    if (!parse_integer(args[3], budget)) {
        return error("SYNTAX");
    }
    if (budget < 0) {
        return error("BUDGET");
    }
    if (find_team(state, team_id) != nullptr) {
        return error("TEAM_EXISTS");
    }
    if (static_cast<int>(state.teams.size()) >= MAX_TEAMS) {
        return error("LIMIT");
    }
    state.teams.push_back(new_team(team_id, name, sport, budget));
    Action action;
    action.kind = 1;
    action.team_a_id = team_id;
    record_action(history, action);
    return "OK INIT " + team_id + " " + std::to_string(budget);
}

std::string cmd_sign(State &state, History &history,
                     const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return error("SYNTAX");
    }
    const std::string &team_id = args[0];
    const std::string &player_id = args[1];
    const std::string &name = args[2];
    const std::string &position = args[3];
    if (!valid_id(team_id) || !valid_id(player_id) || !valid_name(name)) {
        return error("LIMIT");
    }
    if (!valid_position(position)) {
        return error("VALUE");
    }
    long long salary = 0;
    long long rating_value = 0;
    if (!parse_integer(args[4], salary) || !parse_integer(args[5], rating_value)) {
        return error("SYNTAX");
    }
    if (salary < 0) {
        return error("SALARY");
    }
    if (rating_value < 1 || rating_value > 100) {
        return error("RATING");
    }
    Team *team = find_team(state, team_id);
    if (team == nullptr) {
        return error("TEAM_NOT_FOUND");
    }
    if (find_player(state, player_id) != nullptr) {
        return error("PLAYER_EXISTS");
    }
    if (team->player_count >= MAX_ROSTER) {
        return error("CAPACITY");
    }
    if (team->budget < salary) {
        return error("BUDGET");
    }
    if (static_cast<int>(state.players.size()) >= MAX_PLAYERS) {
        return error("LIMIT");
    }
    Team before_team = *team;
    team->budget -= salary;
    team->player_count += 1;
    int rating = static_cast<int>(rating_value);
    state.players.push_back(
        new_player(player_id, name, team_id, position, salary, rating)
    );
    Action action;
    action.kind = 2;
    action.team_a_id = team_id;
    action.team_a = before_team;
    action.player_id = player_id;
    record_action(history, action);
    return "OK SIGN " + player_id + " " + team_id + " " +
           std::to_string(rating) + " " + std::to_string(team->budget);
}

std::string cmd_train(State &state, History &history,
                      const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return error("SYNTAX");
    }
    const std::string &player_id = args[0];
    if (!valid_id(player_id)) {
        return error("LIMIT");
    }
    long long units_value = 0;
    if (!parse_integer(args[1], units_value)) {
        return error("SYNTAX");
    }
    if (units_value < 1 || units_value > 10) {
        return error("VALUE");
    }
    int units = static_cast<int>(units_value);
    Player *player = find_player(state, player_id);
    if (player == nullptr) {
        return error("PLAYER_NOT_FOUND");
    }
    Team *team = find_team(state, player->team_id);
    if (team == nullptr) {
        return error("TEAM_NOT_FOUND");
    }
    long long cost = static_cast<long long>(units) *
                     (player->rating + 25) * 10LL;
    if (team->budget < cost) {
        return error("BUDGET");
    }
    Team before_team = *team;
    Player before_player = *player;
    int old_rating = player->rating;
    player->rating = std::min(100, old_rating + units * 2);
    player->training += units;
    team->budget -= cost;
    Action action;
    action.kind = 3;
    action.team_a_id = team->id;
    action.team_a = before_team;
    action.player_id = player_id;
    action.player = before_player;
    record_action(history, action);
    return "OK TRAIN " + player_id + " " + std::to_string(old_rating) +
           " " + std::to_string(player->rating) + " " +
           std::to_string(team->budget);
}

std::string cmd_release(State &state, History &history,
                        const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return error("SYNTAX");
    }
    const std::string &player_id = args[0];
    if (!valid_id(player_id)) {
        return error("LIMIT");
    }
    Player *player = find_player(state, player_id);
    if (player == nullptr) {
        return error("PLAYER_NOT_FOUND");
    }
    Team *team = find_team(state, player->team_id);
    if (team == nullptr) {
        return error("TEAM_NOT_FOUND");
    }
    Team before_team = *team;
    Player before_player = *player;
    long long refund = player->salary / 2;
    team->budget += refund;
    if (team->player_count > 0) {
        team->player_count -= 1;
    }
    player->active = false;
    Action action;
    action.kind = 4;
    action.team_a_id = team->id;
    action.team_a = before_team;
    action.player_id = player_id;
    action.player = before_player;
    record_action(history, action);
    return "OK RELEASE " + player_id + " " + std::to_string(refund) +
           " " + std::to_string(team->budget);
}

std::string cmd_match(State &state, History &history,
                      const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return error("SYNTAX");
    }
    const std::string &home_id = args[0];
    const std::string &away_id = args[1];
    if (!valid_id(home_id) || !valid_id(away_id)) {
        return error("LIMIT");
    }
    if (home_id == away_id) {
        return error("SAME_TEAM");
    }
    Team *home = find_team(state, home_id);
    Team *away = find_team(state, away_id);
    if (home == nullptr || away == nullptr) {
        return error("TEAM_NOT_FOUND");
    }
    if (home->sport != away->sport) {
        return error("SPORT");
    }
    if (active_roster(state, *home).empty() ||
        active_roster(state, *away).empty()) {
        return error("ROSTER");
    }
    long long home_power = team_power(state, *home);
    long long away_power = team_power(state, *away);
    long long home_goals = (home_power * 3LL + 60LL) / 100LL;
    long long away_goals = (away_power * 3LL + 20LL) / 100LL;
    Team before_home = *home;
    Team before_away = *away;
    home->gf += static_cast<int>(home_goals);
    home->ga += static_cast<int>(away_goals);
    away->gf += static_cast<int>(away_goals);
    away->ga += static_cast<int>(home_goals);
    std::string result = "DRAW";
    if (home_goals > away_goals) {
        home->wins += 1;
        away->losses += 1;
        result = "HOME";
    } else if (home_goals < away_goals) {
        away->wins += 1;
        home->losses += 1;
        result = "AWAY";
    } else {
        home->draws += 1;
        away->draws += 1;
    }
    Action action;
    action.kind = 5;
    action.team_a_id = home_id;
    action.team_a = before_home;
    action.team_b_id = away_id;
    action.team_b = before_away;
    record_action(history, action);
    return "OK MATCH " + home_id + " " + away_id + " " +
           std::to_string(home_goals) + " " + std::to_string(away_goals) +
           " " + result;
}
