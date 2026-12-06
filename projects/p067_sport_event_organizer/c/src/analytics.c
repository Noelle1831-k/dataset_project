#include "app.h"

void analytics_print_stats(const Store *state) {
    int total_teams = 0;
    int total_players = 0;
    int referees = 0;
    int played = 0;
    for (int index = 0; index < state->event_count; index++) {
        const Event *event = &state->events[index];
        total_teams += event->team_count;
        total_players += event->total_players;
        if (event->referee[0] != '\0') {
            referees++;
        }
        if (event->played) {
            played++;
        }
    }
    int average_players = 0;
    if (total_teams > 0) {
        average_players = total_players / total_teams;
    }
    int top_id = rank_top_played(state);
    printf("STATS events=%d teams=%d players=%d referees=%d played=%d "
           "avg_players=%d top=", state->event_count, total_teams, total_players,
           referees, played, average_players);
    if (top_id == 0) {
        printf("NONE\n");
    } else {
        printf("%d\n", top_id);
    }
}
