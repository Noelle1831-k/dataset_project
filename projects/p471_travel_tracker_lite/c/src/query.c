#include "app.h"

/* Read-only filtering, ordering and rendering of trip rows. */

const char *normalize_mode(const char *text) {
    static const char *modes[] = {"ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED"};
    for (int i = 0; i < 5; i += 1) {
        if (strcmp(text, modes[i]) == 0) {
            return modes[i];
        }
    }
    return NULL;
}

bool matches(const Trip *trip, const char *mode) {
    if (strcmp(mode, "ALL") == 0) {
        return true;
    }
    if (strcmp(mode, "FLAGGED") == 0) {
        return is_flagged(trip);
    }
    return strcmp(status_of(trip), mode) == 0;
}

static int row_cmp(const void *pa, const void *pb) {
    Trip *left = *(Trip **)pa;
    Trip *right = *(Trip **)pb;
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    if (left->end != right->end) {
        return left->end < right->end ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int select_trips(Store *store, const char *mode, Trip **out, int max) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (count >= max) {
            break;
        }
        if (matches(&store->trips[i], mode)) {
            out[count] = &store->trips[i];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(Trip *), row_cmp);
    return count;
}

void format_trip(const Trip *trip, char *out, size_t size) {
    char acts[MAX_TOKEN];
    acts[0] = '\0';
    if (trip->nacts == 0) {
        strcpy(acts, "-");
    } else {
        for (int i = 0; i < trip->nacts; i += 1) {
            if (i > 0) {
                strcat(acts, ",");
            }
            strcat(acts, trip->acts[i]);
        }
    }
    snprintf(out, size, "TRIP %s %s %d %d %s %lld %d %d %s",
             trip->id, trip->dest, trip->start, trip->end, status_of(trip),
             trip->budget, trip->score, trip->nacts, acts);
}

void render_list(Store *store, const char *mode) {
    Trip *rows[MAX_TRIPS];
    char line[MAX_LINE];
    int count = select_trips(store, mode, rows, MAX_TRIPS);
    for (int i = 0; i < count; i += 1) {
        format_trip(rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("COUNT %d\n", count);
}
