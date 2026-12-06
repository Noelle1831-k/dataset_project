#include "app.h"

static void sort_roster(Player **roster, int count) {
    for (int index = 1; index < count; index += 1) {
        Player *current = roster[index];
        int scan = index - 1;
        while (scan >= 0) {
            Player *other = roster[scan];
            if (other->rating > current->rating) {
                break;
            }
            if (other->rating == current->rating &&
                strcmp(other->id, current->id) < 0) {
                break;
            }
            roster[scan + 1] = other;
            scan -= 1;
        }
        roster[scan + 1] = current;
    }
}

static void print_player(const Player *player) {
    printf("PLAYER %s %s %s %s %d %lld %d %d\n",
           player->id, player->name, player->team_id, player->position,
           player->rating, player->salary, player->training, player->apps);
}

static void print_team(State *state, Team *team) {
    printf("TEAM %s %s %s %lld %d %d %d %d %d %lld\n",
           team->id, team->name, team->sport, team->budget,
           team->player_count, team->wins, team->draws, team->losses,
           team_points(team), team_power(state, team));
}

static void query_team(State *state, const char *team_id) {
    if (!valid_id(team_id)) {
        print_error("LIMIT");
        return;
    }
    Team *team = find_team(state, team_id);
    if (team == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
    }
    Player *roster[MAX_ROSTER];
    int count = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->team_id, team->id) == 0) {
            if (count < MAX_ROSTER) {
                roster[count] = player;
                count += 1;
            }
        }
    }
    sort_roster(roster, count);
    print_team(state, team);
    for (int index = 0; index < count; index += 1) {
        print_player(roster[index]);
    }
}

static void query_player(State *state, const char *player_id) {
    if (!valid_id(player_id)) {
        print_error("LIMIT");
        return;
    }
    Player *player = find_player(state, player_id);
    if (player == NULL) {
        print_error("PLAYER_NOT_FOUND");
        return;
    }
    print_player(player);
}

static void query_stats(State *state, const char *team_id) {
    if (!valid_id(team_id)) {
        print_error("LIMIT");
        return;
    }
    Team *team = find_team(state, team_id);
    if (team == NULL) {
        print_error("TEAM_NOT_FOUND");
        return;
    }
    TeamStats stats = team_stats(state, team);
    printf("STATS %s %d %lld %d %d %d %lld %lld %d %lld\n",
           team->id, stats.players, stats.payroll, stats.average,
           stats.median, stats.maximum, stats.goals_for, stats.goals_against,
           stats.win_bp, stats.power);
}

static void query_rank(State *state, const char *sport,
                       const char *raw_limit) {
    if (!valid_sport(sport)) {
        print_error("LIMIT");
        return;
    }
    long long limit_value = 0;
    if (!parse_long(raw_limit, &limit_value)) {
        print_error("SYNTAX");
        return;
    }
    if (limit_value < 1 || limit_value > 100) {
        print_error("VALUE");
        return;
    }
    RankRow rows[MAX_TEAMS];
    int count = ranking_rows(state, sport, (int)limit_value, rows);
    if (count == 0) {
        printf("RANK 0\n");
        return;
    }
    for (int index = 0; index < count; index += 1) {
        const Team *team = rows[index].team;
        printf("R %d %s %d %d %d %d %lld\n",
               rows[index].position, team->id, rows[index].points,
               team->wins, team->draws, team->losses, rows[index].power);
    }
}

void cmd_query(State *state, int argc, char **argv) {
    if (argc < 1) {
        print_error("SYNTAX");
        return;
    }
    const char *kind = argv[0];
    if (strcmp(kind, "TEAM") == 0) {
        if (argc != 2) {
            print_error("SYNTAX");
            return;
        }
        query_team(state, argv[1]);
        return;
    }
    if (strcmp(kind, "PLAYER") == 0) {
        if (argc != 2) {
            print_error("SYNTAX");
            return;
        }
        query_player(state, argv[1]);
        return;
    }
    if (strcmp(kind, "STATS") == 0) {
        if (argc != 2) {
            print_error("SYNTAX");
            return;
        }
        query_stats(state, argv[1]);
        return;
    }
    if (strcmp(kind, "RANK") == 0) {
        if (argc != 3) {
            print_error("SYNTAX");
            return;
        }
        query_rank(state, argv[1], argv[2]);
        return;
    }
    print_error("SYNTAX");
}
