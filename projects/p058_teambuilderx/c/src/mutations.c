#include "app.h"

void cmd_init(State *state, History *history, int argc, char **argv) {
    if (argc != 4) {
        print_error("SYNTAX");
        return;
    }
    const char *team_id = argv[0];
    const char *name = argv[1];
    const char *sport = argv[2];
    if (!valid_id(team_id) || !valid_name(name) || !valid_sport(sport)) {
        print_error("LIMIT");
        return;
    }
    long long budget = 0;
    if (!parse_long(argv[3], &budget)) {
        print_error("SYNTAX");
        return;
    }
    if (budget < 0) {
        print_error("BUDGET");
        return;
    }
    if (find_team(state, team_id) != NULL) {
        print_error("TEAM_EXISTS");
        return;
    }
    if (state->team_count >= MAX_TEAMS) {
        print_error("LIMIT");
        return;
    }
    state->teams[state->team_count] =
        create_team(team_id, name, sport, budget);
    state->team_count += 1;
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = 1;
    copy_text(action.team_a_id, ID_LEN, team_id);
    record_action(history, &action);
    printf("OK INIT %s %lld\n", team_id, budget);
}

void cmd_sign(State *state, History *history, int argc, char **argv) {
    if (argc != 6) {
        print_error("SYNTAX");
        return;
    }
    const char *team_id = argv[0];
    const char *player_id = argv[1];
    const char *name = argv[2];
    const char *position = argv[3];
    if (!valid_id(team_id) || !valid_id(player_id) || !valid_name(name)) {
        print_error("LIMIT");
        return;
    }
    if (!valid_position(position)) {
        print_error("VALUE");
        return;
    }
    long long salary = 0;
    long long rating_value = 0;
    if (!parse_long(argv[4], &salary) ||
        !parse_long(argv[5], &rating_value)) {
        print_error("SYNTAX");
        return;
    }
    if (salary < 0) {
        print_error("SALARY");
        return;
    }
    if (rating_value < 1 || rating_value > 100) {
        print_error("RATING");
        return;
    }
    Team *team = find_team(state, team_id);
    if (team == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
    }
    if (find_player(state, player_id) != NULL) {
        print_error("PLAYER_EXISTS");
        return;
    }
    if (team->player_count >= MAX_ROSTER) {
        print_error("CAPACITY");
        return;
    }
    if (team->budget < salary) {
        print_error("BUDGET");
        return;
    }
    if (state->player_count >= MAX_PLAYERS) {
        print_error("LIMIT");
        return;
    }
    Team before_team = *team;
    int rating = (int)rating_value;
    team->budget -= salary;
    team->player_count += 1;
    state->players[state->player_count] = create_player(
        player_id, name, team_id, position, salary, rating
    );
    state->player_count += 1;
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = 2;
    copy_text(action.team_a_id, ID_LEN, team_id);
    action.team_a = before_team;
    copy_text(action.player_id, ID_LEN, player_id);
    record_action(history, &action);
    printf("OK SIGN %s %s %d %lld\n", player_id, team_id, rating,
           team->budget);
}

void cmd_train(State *state, History *history, int argc, char **argv) {
    if (argc != 2) {
        print_error("SYNTAX");
        return;
    }
    const char *player_id = argv[0];
    if (!valid_id(player_id)) {
        print_error("LIMIT");
        return;
    }
    long long units_value = 0;
    if (!parse_long(argv[1], &units_value)) {
        print_error("SYNTAX");
        return;
    }
    if (units_value < 1 || units_value > 10) {
        print_error("VALUE");
        return;
    }
    int units = (int)units_value;
    Player *player = find_player(state, player_id);
    if (player == NULL) {
        print_error("PLAYER_NOT_FOUND");
        return;
    }
    Team *team = find_team(state, player->team_id);
    if (team == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
    }
    long long cost = (long long)units * (player->rating + 25) * 10LL;
    if (team->budget < cost) {
        print_error("BUDGET");
        return;
    }
    Team before_team = *team;
    Player before_player = *player;
    int old_rating = player->rating;
    int raised = old_rating + units * 2;
    player->rating = raised > 100 ? 100 : raised;
    player->training += units;
    team->budget -= cost;
    Action action;
    memset(&action, 0, sizeof(action));
    action.kind = 3;
    copy_text(action.team_a_id, ID_LEN, team->id);
    action.team_a = before_team;
    copy_text(action.player_id, ID_LEN, player_id);
    action.player = before_player;
    record_action(history, &action);
    printf("OK TRAIN %s %d %d %lld\n", player_id, old_rating, player->rating,
           team->budget);
}

void cmd_release(State *state, History *history, int argc, char **argv) {
    if (argc != 1) {
        print_error("SYNTAX");
        return;
    }
    const char *player_id = argv[0];
    if (!valid_id(player_id)) {
        print_error("LIMIT");
        return;
    }
    Player *player = find_player(state, player_id);
    if (player == NULL) {
        print_error("PLAYER_NOT_FOUND");
        return;
    }
    Team *team = find_team(state, player->team_id);
    if (team == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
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
    memset(&action, 0, sizeof(action));
    action.kind = 4;
    copy_text(action.team_a_id, ID_LEN, team->id);
    action.team_a = before_team;
    copy_text(action.player_id, ID_LEN, player_id);
    action.player = before_player;
    record_action(history, &action);
    printf("OK RELEASE %s %lld %lld\n", player_id, refund, team->budget);
}

void cmd_match(State *state, History *history, int argc, char **argv) {
    if (argc != 2) {
        print_error("SYNTAX");
        return;
    }
    const char *home_id = argv[0];
    const char *away_id = argv[1];
    if (!valid_id(home_id) || !valid_id(away_id)) {
        print_error("LIMIT");
        return;
    }
    if (strcmp(home_id, away_id) == 0) {
        print_error("SAME_TEAM");
        return;
    }
    Team *home = find_team(state, home_id);
    Team *away = find_team(state, away_id);
    if (home == NULL || away == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
    }
    if (strcmp(home->sport, away->sport) != 0) {
        print_error("SPORT");
        return;
    }
    if (active_count(state, home) == 0 || active_count(state, away) == 0) {
        print_error("ROSTER");
        return;
    }
    long long home_power = team_power(state, home);
    long long away_power = team_power(state, away);
    long long home_goals = (home_power * 3LL + 60LL) / 100LL;
    long long away_goals = (away_power * 3LL + 20LL) / 100LL;
    Team before_home = *home;
    Team before_away = *away;
    home->gf += (int)home_goals;
    home->ga += (int)away_goals;
    away->gf += (int)away_goals;
    away->ga += (int)home_goals;
    const char *result = "DRAW";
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
    memset(&action, 0, sizeof(action));
    action.kind = 5;
    copy_text(action.team_a_id, ID_LEN, home_id);
    copy_text(action.team_b_id, ID_LEN, away_id);
    action.team_a = before_home;
    action.team_b = before_away;
    record_action(history, &action);
    printf("OK MATCH %s %s %lld %lld %s\n", home_id, away_id,
           home_goals, away_goals, result);
}
