#include "app.h"

static void copy_text(char *dest, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dest, src, length);
    dest[length] = '\0';
}

EventStats event_stats(Event **events, int count) {
    EventStats stats;
    int i = 0;
    stats.total = count;
    stats.done = 0;
    stats.open = 0;
    stats.next = NULL;
    while (i < count) {
        if (events[i]->done) {
            stats.done += 1;
        } else if (stats.next == NULL) {
            stats.next = events[i];
        }
        i += 1;
    }
    stats.open = stats.total - stats.done;
    return stats;
}

const char *bp_category(bool has_sys, int sys_value, bool has_dia, int dia_value) {
    if (!has_sys || !has_dia) {
        return "NA";
    }
    if (sys_value < 120 && dia_value < 80) {
        return "NORMAL";
    }
    if (sys_value < 130 && dia_value < 80) {
        return "ELEVATED";
    }
    return "HYPERTENSION";
}

const char *goal_state(const char *kind, bool has_latest, int latest, int target) {
    if (!has_latest) {
        return "NODATA";
    }
    if (strcmp(kind, "H") == 0) {
        return latest >= target ? "MET" : "PENDING";
    }
    return latest <= target ? "MET" : "PENDING";
}

int metric_candidates(Store *st, const char *kind, Candidate *out, int cap) {
    Member *members[MEMBER_LIMIT];
    int member_total = members_sorted(st, members, MEMBER_LIMIT);
    int count = 0;
    int i = 0;
    while (i < member_total) {
        int value = 0;
        if (latest_vital(st, members[i]->id, kind, &value)) {
            if (count < cap) {
                copy_text(out[count].mid, 17, members[i]->id);
                out[count].value = value;
            }
            count += 1;
        }
        i += 1;
    }
    return count < cap ? count : cap;
}

GoalCounts goal_counts(Store *st) {
    GoalCounts counts;
    int i = 0;
    counts.total = 0;
    counts.met = 0;
    counts.pending = 0;
    counts.nodata = 0;
    while (i < GOAL_LIMIT) {
        if (st->goals[i].used) {
            Goal *goal = &st->goals[i];
            int latest = 0;
            bool has_latest = latest_vital(st, goal->mid, goal->kind, &latest);
            const char *state = goal_state(goal->kind, has_latest, latest, goal->target);
            counts.total += 1;
            if (strcmp(state, "MET") == 0) {
                counts.met += 1;
            } else if (strcmp(state, "PENDING") == 0) {
                counts.pending += 1;
            } else {
                counts.nodata += 1;
            }
        }
        i += 1;
    }
    return counts;
}

BpCounts bp_counts(Store *st) {
    BpCounts counts;
    Member *members[MEMBER_LIMIT];
    int total = members_sorted(st, members, MEMBER_LIMIT);
    int i = 0;
    counts.normal = 0;
    counts.elevated = 0;
    counts.hypertension = 0;
    counts.na = 0;
    while (i < total) {
        int sys_value = 0;
        int dia_value = 0;
        bool has_sys = latest_vital(st, members[i]->id, "SYS", &sys_value);
        bool has_dia = latest_vital(st, members[i]->id, "DIA", &dia_value);
        const char *category = bp_category(has_sys, sys_value, has_dia, dia_value);
        if (strcmp(category, "NORMAL") == 0) {
            counts.normal += 1;
        } else if (strcmp(category, "ELEVATED") == 0) {
            counts.elevated += 1;
        } else if (strcmp(category, "HYPERTENSION") == 0) {
            counts.hypertension += 1;
        } else {
            counts.na += 1;
        }
        i += 1;
    }
    return counts;
}

EventStats event_totals(Store *st) {
    Event *events[EVENT_LIMIT];
    int total = all_events_sorted(st, events, EVENT_LIMIT);
    return event_stats(events, total);
}
