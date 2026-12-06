#include "app.h"

const char *query_status(const Event *event) {
    if (event->played) {
        return "PLAYED";
    }
    if (event->total_players >= event->capacity) {
        return "FULL";
    }
    return "OPEN";
}

int query_filter(const Store *state, const char *mode, const char *text_arg,
                 int date_arg, int *output, int max_output) {
    int count = 0;
    for (int index = 0; index < state->event_count; index++) {
        const Event *event = &state->events[index];
        int keep = strcmp(mode, "ALL") == 0;
        if (strcmp(mode, "SPORT") == 0) {
            keep = strcmp(event->sport, text_arg) == 0;
        } else if (strcmp(mode, "DATE") == 0) {
            keep = event->date == date_arg;
        } else if (strcmp(mode, "LOC") == 0) {
            keep = strcmp(event->location, text_arg) == 0;
        }
        if (keep && count < max_output) {
            output[count] = index;
            count++;
        }
    }
    return count;
}

void query_print_event(const Event *event) {
    const char *referee = event->referee;
    if (referee[0] == '\0') {
        referee = "-";
    }
    printf("EVENT %d %s %d %s %d %d %s %s %d-%d\n", event->id, event->sport,
           event->date, event->location, event->capacity, event->team_count,
           referee, query_status(event), event->home_score, event->away_score);
}
