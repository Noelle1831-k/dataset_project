#include "app.h"

int query_team(const State *state, int team_id)
{
    const Team *team = find_team_const(state, team_id);
    if (team == NULL) {
        return 0;
    }
    printf("TEAM id=%d name=%s market=%d fanbase=%lld played=%d won=%d "
           "drawn=%d lost=%d gf=%d ga=%d gd=%d points=%d\n",
           team->team_id, team->name, team->market, team->fanbase,
           team->played, team->won, team->drawn, team->lost,
           team->gf, team->ga, team_goal_diff(team), team->points);
    return 1;
}

void query_players(const State *state, int team_id, const char *role)
{
    Player rows[LR_MAX_PLAYERS];
    int count = 0;
    int i;
    int j;
    for (i = 0; i < state->player_count; ++i) {
        Player player = state->players[i];
        if (team_id >= 0 && player.team_id != team_id) {
            continue;
        }
        if (role != NULL && role[0] != '\0' && strcmp(player.role, role) != 0) {
            continue;
        }
        rows[count] = player;
        count += 1;
    }
    for (i = 1; i < count; ++i) {
        Player key = rows[i];
        j = i - 1;
        while (j >= 0 && rows[j].player_id > key.player_id) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    printf("COUNT %d\n", count);
    for (i = 0; i < count; ++i) {
        Player player = rows[i];
        printf("PLAYER id=%d team=%d name=%s role=%s rating=%d salary=%lld\n",
               player.player_id, player.team_id, player.name,
               player.role, player.rating, player.salary);
    }
}

void query_standings(const State *state)
{
    Team rows[LR_MAX_TEAMS];
    int count = rank_teams(state, rows);
    int i;
    printf("STANDINGS %d\n", count);
    for (i = 0; i < count; ++i) {
        Team team = rows[i];
        printf("ROW rank=%d team=%d name=%s played=%d points=%d gd=%d gf=%d\n",
               i + 1, team.team_id, team.name, team.played,
               team.points, team_goal_diff(&team), team.gf);
    }
}

void query_top(const State *state, int limit)
{
    Player rows[LR_MAX_PLAYERS];
    int count = rank_players(state, rows, limit);
    int i;
    printf("TOP %d\n", count);
    for (i = 0; i < count; ++i) {
        Player player = rows[i];
        printf("RANK %d id=%d name=%s team=%d rating=%d salary=%lld\n",
               i + 1, player.player_id, player.name, player.team_id,
               player.rating, player.salary);
    }
}
