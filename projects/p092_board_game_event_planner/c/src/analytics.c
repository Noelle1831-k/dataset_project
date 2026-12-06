#include "app.h"

static const char *TIER_ORDER[5] = {"NOVICE", "CASUAL", "REGULAR", "VETERAN", "EXPERT"};

void tier_spread(const State *state, const char *eid, char *out, size_t cap) {
    int bucket[5] = {0, 0, 0, 0, 0};
    int i = 0;
    while (i < state->attendee_count) {
        if (strcmp(state->attendees[i].eid, eid) == 0) {
            int pi = find_player(state, state->attendees[i].pid);
            if (pi >= 0) {
                int tier = state->players[pi].tier;
                if (tier >= 1 && tier <= 5) {
                    bucket[tier - 1] += 1;
                }
            }
        }
        i += 1;
    }
    size_t used = 0;
    out[0] = '\0';
    i = 0;
    while (i < 5 && used + 1 < cap) {
        size_t remain = cap - used;
        int wrote = snprintf(out + used, remain, "%s%s:%d",
                             i > 0 ? "," : "", TIER_ORDER[i], bucket[i]);
        if (wrote < 0 || (size_t)wrote >= remain) {
            break;
        }
        used += (size_t)wrote;
        i += 1;
    }
}

int cmd_stats(const State *state, const History *hist) {
    int attendees = state->attendee_count;
    int events = state->event_count;
    int mean = 0;
    if (events > 0) {
        mean = attendees * 1000 / events;
    }
    const char *best_id = "-";
    int best_count = 0;
    top_event(state, &best_id, &best_count);
    printf("STATS events=%d players=%d games=%d sessions=%d attendees=%d\n",
           events, state->player_count, state->game_count,
           state->session_count, attendees);
    printf("MEAN party_milli=%d top_event=%s top_count=%d undo_depth=%d\n",
           mean, best_id, best_count, history_depth(hist));
    if (strcmp(best_id, "-") != 0) {
        char spread[256];
        tier_spread(state, best_id, spread, sizeof(spread));
        printf("TIERS %s\n", spread);
    } else {
        printf("TIERS -\n");
    }
    return 1;
}
