#include "app.h"

void format_state(const Session *session, const Track *track, char *out, size_t cap) {
    snprintf(out, cap,
             "STATE car=%s track=%s corner=%d/%d score=%lld combo=%d max=%d fuel=%d/%d drifts=%d",
             session->car, session->track, session->corner_index, track->corner_count,
             session->score, session->combo, session->max_combo, session->fuel,
             session->fuel_cap, session->drifts);
}

int filter_runs(const Run *runs, int count, const char *car_id, Run *out, int cap) {
    int written = 0;
    int index = 0;
    while (index < count && written < cap) {
        if (car_id == NULL || strcmp(runs[index].car, car_id) == 0) {
            out[written] = runs[index];
            written += 1;
        }
        index += 1;
    }
    return written;
}

int count_distinct(const Run *runs, int count, int by_car) {
    int distinct = 0;
    int index = 0;
    while (index < count) {
        const char *value = by_car ? runs[index].car : runs[index].track;
        int prior = 0;
        int other = 0;
        while (other < index) {
            const char *seen = by_car ? runs[other].car : runs[other].track;
            if (strcmp(seen, value) == 0) {
                prior = 1;
                break;
            }
            other += 1;
        }
        if (!prior) {
            distinct += 1;
        }
        index += 1;
    }
    return distinct;
}

long long total_score(const Run *runs, int count) {
    long long total = 0;
    int index = 0;
    while (index < count) {
        total += runs[index].score;
        index += 1;
    }
    return total;
}
