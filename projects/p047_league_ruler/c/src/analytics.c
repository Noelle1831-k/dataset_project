#include "app.h"

void print_stats(const State *state)
{
    const Team *top;
    const char *roles[4] = {"GK", "DEF", "MID", "FWD"};
    int r;
    printf("STATS teams=%d players=%d budget=%lld wage_bill=%lld "
           "cap=%lld matches=%d goals=%d revenue=%lld\n",
           state->team_count, state->player_count, state->budget,
           state->wage_bill, state->wage_cap, state->matches,
           state->goals, state->revenue);
    top = leader(state);
    if (top == NULL) {
        printf("LEADER team=0 name=NONE points=0 gd=0\n");
    } else {
        printf("LEADER team=%d name=%s points=%d gd=%d\n",
               top->team_id, top->name, top->points, team_goal_diff(top));
    }
    for (r = 0; r < 4; ++r) {
        int count = 0;
        long long total = 0;
        long long average;
        int i;
        for (i = 0; i < state->player_count; ++i) {
            if (strcmp(state->players[i].role, roles[r]) == 0) {
                count += 1;
                total += state->players[i].rating;
            }
        }
        average = count > 0 ? total / count : 0;
        printf("ROLE %s count=%d avg=%lld\n", roles[r], count, average);
    }
}
