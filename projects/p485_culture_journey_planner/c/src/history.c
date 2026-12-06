#include "app.h"

void cmd_undo(State *state, Buffer *out) {
    HistoryEntry entry;
    int index;
    buf_init(out);
    if (!pop_record(state, &entry)) {
        buf_add(out, "ERR NO_UNDO");
        return;
    }
    if (strcmp(entry.action, "ADD_SITE") == 0) {
        drop_site(state, entry.site);
    } else if (strcmp(entry.action, "ADD_TRIP") == 0) {
        drop_trip(state, entry.trip);
    } else if (strcmp(entry.action, "PLAN") == 0) {
        Trip *trip = find_trip(state, entry.trip);
        if (trip == NULL) {
            buf_add(out, "ERR NO_UNDO");
            return;
        }
        index = find_visit(trip, entry.site);
        if (index >= 0) {
            while (index + 1 < trip->visit_count) {
                trip->visits[index] = trip->visits[index + 1];
                index++;
            }
            trip->visit_count--;
        }
    } else if (strcmp(entry.action, "UNPLAN") == 0) {
        Trip *trip = find_trip(state, entry.trip);
        if (trip == NULL) {
            buf_add(out, "ERR NO_UNDO");
            return;
        }
        if (trip->visit_count < MAX_VISITS) {
            Visit *visit = &trip->visits[trip->visit_count];
            copy_text(visit->site, ID_MAX, entry.site);
            visit->day = entry.day;
            trip->visit_count++;
        }
    } else if (strcmp(entry.action, "RATE") == 0) {
        Site *site = find_site(state, entry.site);
        if (site == NULL) {
            buf_add(out, "ERR NO_UNDO");
            return;
        }
        site->rating = entry.old_rating;
    } else {
        buf_add(out, "ERR NO_UNDO");
        return;
    }
    buf_add(out, "OK ");
    buf_add(out, entry.action);
}
