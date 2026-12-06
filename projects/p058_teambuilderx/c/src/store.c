#include "app.h"

void init_state(State *state) {
    state->team_count = 0;
    state->player_count = 0;
}

Team *find_team(State *state, const char *team_id) {
    for (int index = 0; index < state->team_count; index += 1) {
        if (strcmp(state->teams[index].id, team_id) == 0) {
            return &state->teams[index];
        }
    }
    return NULL;
}

Player *find_player(State *state, const char *player_id) {
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->id, player_id) == 0) {
            return player;
        }
    }
    return NULL;
}

Player *find_player_any(State *state, const char *player_id) {
    for (int index = state->player_count - 1; index >= 0; index -= 1) {
        if (strcmp(state->players[index].id, player_id) == 0) {
            return &state->players[index];
        }
    }
    return NULL;
}

int active_count(State *state, const Team *team) {
    int count = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->team_id, team->id) == 0) {
            count += 1;
        }
    }
    return count;
}

long long team_power(State *state, const Team *team) {
    long long total = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->team_id, team->id) == 0) {
            total += player->rating + position_bonus(player->position);
        }
    }
    return total;
}

int team_points(const Team *team) {
    return team->wins * 3 + team->draws;
}

Team create_team(const char *id, const char *name, const char *sport,
                 long long budget) {
    Team team;
    memset(&team, 0, sizeof(team));
    copy_text(team.id, ID_LEN, id);
    copy_text(team.name, NAME_LEN, name);
    copy_text(team.sport, SPORT_LEN, sport);
    team.budget = budget;
    return team;
}

Player create_player(const char *id, const char *name, const char *team_id,
                     const char *position, long long salary, int rating) {
    Player player;
    memset(&player, 0, sizeof(player));
    copy_text(player.id, ID_LEN, id);
    copy_text(player.name, NAME_LEN, name);
    copy_text(player.team_id, ID_LEN, team_id);
    copy_text(player.position, POSITION_LEN, position);
    player.salary = salary;
    player.rating = rating;
    player.active = true;
    return player;
}

bool remove_team(State *state, const char *team_id) {
    for (int index = 0; index < state->team_count; index += 1) {
        if (strcmp(state->teams[index].id, team_id) == 0) {
            int remaining = state->team_count - index - 1;
            if (remaining > 0) {
                memmove(&state->teams[index], &state->teams[index + 1],
                        (size_t)remaining * sizeof(Team));
            }
            state->team_count -= 1;
            return true;
        }
    }
    return false;
}
