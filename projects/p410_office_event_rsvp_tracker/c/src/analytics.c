#include "app.h"

void tally_event(const Event *event, Tally *tally) {
    tally->yes = 0;
    tally->no = 0;
    tally->maybe = 0;
    tally->pending = 0;
    tally->headcount = 0;
    tally->max_party = 0;
    for (int i = 0; i < event->guest_count; i += 1) {
        const Guest *guest = &event->guests[i];
        if (guest->status == STATUS_YES) {
            tally->yes += 1;
            tally->headcount += guest->party;
            if (guest->party > tally->max_party) {
                tally->max_party = guest->party;
            }
        } else if (guest->status == STATUS_NO) {
            tally->no += 1;
        } else if (guest->status == STATUS_MAYBE) {
            tally->maybe += 1;
        } else {
            tally->pending += 1;
        }
    }
}

int safe_ratio(int numerator, int denominator, int scale) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * scale) / denominator;
}

void stats_line(const Event *event) {
    Tally tally;
    tally_event(event, &tally);
    int invited = event->guest_count;
    int fill_bp = safe_ratio(tally.headcount, event->capacity, 10000);
    int mean_bp = safe_ratio(tally.headcount, tally.yes, 100);
    int overbook = 0;
    if (tally.headcount > event->capacity) {
        overbook = 1;
    }
    printf("STATS %s %d %d %d %d %d %d %d %d %d %d\n", event->id, invited, tally.yes, tally.no,
           tally.maybe, tally.pending, tally.headcount, fill_bp, mean_bp, tally.max_party,
           overbook);
}

void handle_stats(State *state, char **parts, int count) {
    if (count != 2) {
        printf("ERR ARITY\n");
        return;
    }
    Event *event = find_event(state, parts[1]);
    if (event == NULL) {
        printf("ERR NO_EVENT\n");
        return;
    }
    stats_line(event);
}

static int compare_event(const void *left, const void *right) {
    Event *a = ((Event **)left)[0];
    Event *b = ((Event **)right)[0];
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void handle_cal(State *state, char **parts, int count) {
    if (count != 3) {
        printf("ERR ARITY\n");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(parts[1], 0, 1000000, &low) || !parse_int(parts[2], 0, 1000000, &high)) {
        printf("ERR BAD_TIME\n");
        return;
    }
    if (low > high) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    Event *picked[MAX_EVENTS];
    int total = 0;
    for (int i = 0; i < state->event_count; i += 1) {
        Event *event = &state->events[i];
        if (event->start >= low && event->start <= high) {
            picked[total] = event;
            total += 1;
        }
    }
    qsort(picked, (size_t)total, sizeof(Event *), compare_event);
    printf("CAL %d\n", total);
    for (int i = 0; i < total; i += 1) {
        Event *event = picked[i];
        Tally tally;
        tally_event(event, &tally);
        printf("%s %d %s %d %d %d\n", event->id, event->start, event->name, event->capacity,
               tally.yes, tally.headcount);
    }
}
