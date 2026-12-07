#include "app.h"

const char *pick_top_team(const World *state) {
    if (state->team_kills[0] > state->team_kills[1]) {
        return "A";
    }
    if (state->team_kills[1] > state->team_kills[0]) {
        return "B";
    }
    if (state->team_damage[0] > state->team_damage[1]) {
        return "A";
    }
    if (state->team_damage[1] > state->team_damage[0]) {
        return "B";
    }
    return "NONE";
}

Result arena_stats(World *state, const ParsedCommand *command) {
    if (command->argc != 0) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    int tanks = state->tank_count;
    int avg_hp = 0;
    if (tanks > 0) {
        avg_hp = team_hp_total(state) / tanks;
    }
    int total_kills = state->team_kills[0] + state->team_kills[1];
    int total_damage = state->team_damage[0] + state->team_damage[1];
    char text[256];
    snprintf(text, sizeof(text),
             "STATS tanks=%d destroyed=%d powerups=%d total_kills=%d "
             "total_damage=%d avg_hp=%d top_team=%s A=%d/%d/%d B=%d/%d/%d",
             tanks, state->destroyed, state->power_count, total_kills,
             total_damage, avg_hp, pick_top_team(state),
             team_alive(state, "A"), state->team_kills[0],
             state->team_damage[0], team_alive(state, "B"),
             state->team_kills[1], state->team_damage[1]);
    return result_text(text);
}
