#include "app.h"

static void change_fanbase(Team *team, long long delta)
{
    long long next = team->fanbase + delta;
    team->fanbase = next > 0 ? next : 0;
}

const char *create_team(State *state, int team_id, const char *name, int market)
{
    Team *team;
    if (!state->initialized) {
        return "NO_INIT";
    }
    if (find_team(state, team_id) != NULL) {
        return "EXISTS";
    }
    if (state->team_count >= LR_MAX_TEAMS) {
        return "LIMIT";
    }
    team = &state->teams[state->team_count];
    memset(team, 0, sizeof(Team));
    team->team_id = team_id;
    snprintf(team->name, sizeof(team->name), "%s", name);
    team->market = market;
    team->fanbase = (long long)market * 1000LL;
    state->team_count += 1;
    return NULL;
}

const char *sign_player(State *state, int player_id, int team_id, const char *name,
                        const char *role, int rating, long long salary)
{
    Player *player;
    if (!state->initialized) {
        return "NO_INIT";
    }
    if (find_player(state, player_id) != NULL) {
        return "EXISTS";
    }
    if (find_team(state, team_id) == NULL) {
        return "NOT_FOUND";
    }
    if (state->player_count >= LR_MAX_PLAYERS) {
        return "LIMIT";
    }
    if (salary > state->budget) {
        return "BUDGET";
    }
    if (state->wage_bill + salary > state->wage_cap) {
        return "WAGE_CAP";
    }
    state->budget -= salary;
    state->wage_bill += salary;
    player = &state->players[state->player_count];
    memset(player, 0, sizeof(Player));
    player->player_id = player_id;
    player->team_id = team_id;
    snprintf(player->name, sizeof(player->name), "%s", name);
    snprintf(player->role, sizeof(player->role), "%s", role);
    player->rating = rating;
    player->salary = salary;
    state->player_count += 1;
    return NULL;
}

const char *record_match(State *state, int home_id, int away_id,
                         int home_goals, int away_goals)
{
    Team *home;
    Team *away;
    long long revenue;
    if (!state->initialized) {
        return "NO_INIT";
    }
    home = find_team(state, home_id);
    if (home == NULL) {
        return "NOT_FOUND";
    }
    away = find_team(state, away_id);
    if (away == NULL) {
        return "NOT_FOUND";
    }
    if (home_id == away_id) {
        return "SELF_MATCH";
    }
    revenue = (long long)home->market * 1500LL + home->fanbase * 3LL
              + (long long)(home_goals + away_goals) * 200LL;
    if (home_goals > away_goals) {
        revenue += 800;
        change_fanbase(home, (long long)home->market * 50LL
                            + (long long)home_goals * 20LL);
        change_fanbase(away, -(long long)away->market * 10LL);
    } else if (home_goals == away_goals) {
        revenue += 300;
        change_fanbase(home, (long long)home->market * 10LL);
        change_fanbase(away, (long long)away->market * 10LL);
    } else {
        change_fanbase(home, -(long long)home->market * 20LL);
        change_fanbase(away, (long long)away->market * 30LL
                            + (long long)away_goals * 10LL);
    }
    home->played += 1;
    away->played += 1;
    home->gf += home_goals;
    home->ga += away_goals;
    away->gf += away_goals;
    away->ga += home_goals;
    state->goals += home_goals + away_goals;
    if (home_goals > away_goals) {
        home->won += 1;
        away->lost += 1;
        home->points += 3;
    } else if (home_goals == away_goals) {
        home->drawn += 1;
        away->drawn += 1;
        home->points += 1;
        away->points += 1;
    } else {
        home->lost += 1;
        away->won += 1;
        away->points += 3;
    }
    state->matches += 1;
    state->revenue += revenue;
    state->budget += revenue;
    return NULL;
}

const char *update_player(State *state, int player_id, int rating, long long salary)
{
    Player *player;
    long long delta;
    long long next_bill;
    if (!state->initialized) {
        return "NO_INIT";
    }
    player = find_player(state, player_id);
    if (player == NULL) {
        return "NOT_FOUND";
    }
    delta = salary - player->salary;
    if (delta > state->budget) {
        return "BUDGET";
    }
    next_bill = state->wage_bill - player->salary + salary;
    if (next_bill > state->wage_cap) {
        return "WAGE_CAP";
    }
    state->budget -= delta;
    state->wage_bill = next_bill;
    player->rating = rating;
    player->salary = salary;
    return NULL;
}

const char *release_player(State *state, int player_id)
{
    int index = -1;
    int i;
    long long salary;
    if (!state->initialized) {
        return "NO_INIT";
    }
    for (i = 0; i < state->player_count; ++i) {
        if (state->players[i].player_id == player_id) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return "NOT_FOUND";
    }
    salary = state->players[index].salary;
    for (i = index; i + 1 < state->player_count; ++i) {
        state->players[i] = state->players[i + 1];
    }
    state->player_count -= 1;
    state->budget += salary;
    state->wage_bill -= salary;
    return NULL;
}

const char *apply_operation(State *state, const Operation *op)
{
    if (strcmp(op->kind, "TEAM") == 0) {
        return create_team(state, op->p1, op->name, op->p2);
    }
    if (strcmp(op->kind, "SIGN") == 0) {
        return sign_player(state, op->p1, op->p2, op->name, op->role,
                           op->p3, op->amount);
    }
    if (strcmp(op->kind, "MATCH") == 0) {
        return record_match(state, op->p1, op->p2, op->p3, op->p4);
    }
    if (strcmp(op->kind, "UPDATE") == 0) {
        return update_player(state, op->p1, op->p3, op->amount);
    }
    if (strcmp(op->kind, "RELEASE") == 0) {
        return release_player(state, op->p1);
    }
    return "ARG";
}
