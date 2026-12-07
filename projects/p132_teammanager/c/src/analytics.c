#include "app.h"

void cmd_stats(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    (void)tokens;
    int skill_total = 0;
    int fatigue_total = 0;
    int skill_max = 0;
    int skill_avg = 0;
    int fatigue_avg = 0;
    int players = state->player_count;
    int i;
    if (!arity(count, 1)) {
        out_push(out, "ERR ARG");
        return;
    }
    for (i = 0; i < players; i += 1) {
        skill_total += state->players[i].skill;
        fatigue_total += state->players[i].fatigue;
        if (state->players[i].skill > skill_max) {
            skill_max = state->players[i].skill;
        }
    }
    if (players > 0) {
        skill_avg = skill_total / players;
        fatigue_avg = fatigue_total / players;
    }
    out_pushf(out, "STATS tick=%d budget=%d players=%d points=%d", state->tick,
              state->budget, players, state->points);
    out_pushf(out, "STATS skill total=%d avg=%d max=%d power=%d fatigue_avg=%d",
              skill_total, skill_avg, skill_max, team_power(state), fatigue_avg);
    out_pushf(out, "STATS roles gk=%d def=%d mid=%d fwd=%d",
              role_count(state, "gk"), role_count(state, "def"),
              role_count(state, "mid"), role_count(state, "fwd"));
    out_push(out, "END STATS");
}
