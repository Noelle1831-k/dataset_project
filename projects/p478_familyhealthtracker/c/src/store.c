#include "app.h"

void init_store(Store *st) {
    memset(st, 0, sizeof(Store));
}

Member *find_member(Store *st, const char *mid) {
    int i = 0;
    while (i < MEMBER_LIMIT) {
        if (st->members[i].used && strcmp(st->members[i].id, mid) == 0) {
            return &st->members[i];
        }
        i += 1;
    }
    return NULL;
}

Event *find_event(Store *st, const char *eid) {
    int i = 0;
    while (i < EVENT_LIMIT) {
        if (st->events[i].used && strcmp(st->events[i].eid, eid) == 0) {
            return &st->events[i];
        }
        i += 1;
    }
    return NULL;
}

Goal *find_goal(Store *st, const char *mid, const char *kind) {
    int i = 0;
    while (i < GOAL_LIMIT) {
        Goal *goal = &st->goals[i];
        if (goal->used && strcmp(goal->mid, mid) == 0 &&
            strcmp(goal->kind, kind) == 0) {
            return goal;
        }
        i += 1;
    }
    return NULL;
}

bool latest_vital(Store *st, const char *mid, const char *kind, int *value) {
    bool found = false;
    int i = 0;
    while (i < VITAL_LIMIT) {
        Vital *rec = &st->vitals[i];
        if (rec->used && strcmp(rec->mid, mid) == 0 &&
            strcmp(rec->kind, kind) == 0) {
            *value = rec->value;
            found = true;
        }
        i += 1;
    }
    return found;
}

bool member_has_data(Store *st, const char *mid) {
    int i = 0;
    while (i < VITAL_LIMIT) {
        if (st->vitals[i].used && strcmp(st->vitals[i].mid, mid) == 0) {
            return true;
        }
        i += 1;
    }
    i = 0;
    while (i < GOAL_LIMIT) {
        if (st->goals[i].used && strcmp(st->goals[i].mid, mid) == 0) {
            return true;
        }
        i += 1;
    }
    i = 0;
    while (i < EVENT_LIMIT) {
        if (st->events[i].used && strcmp(st->events[i].mid, mid) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

int next_sequence(Store *st) {
    st->seq += 1;
    return st->seq;
}

static void sort_members(Member **list, int count) {
    int i = 1;
    while (i < count) {
        Member *key = list[i];
        int j = i - 1;
        while (j >= 0 && strcmp(list[j]->id, key->id) > 0) {
            list[j + 1] = list[j];
            j -= 1;
        }
        list[j + 1] = key;
        i += 1;
    }
}

static bool event_before(Event *left, Event *right) {
    if (left->day != right->day) {
        return left->day < right->day;
    }
    return strcmp(left->eid, right->eid) < 0;
}

static void sort_events(Event **list, int count) {
    int i = 1;
    while (i < count) {
        Event *key = list[i];
        int j = i - 1;
        while (j >= 0 && event_before(key, list[j])) {
            list[j + 1] = list[j];
            j -= 1;
        }
        list[j + 1] = key;
        i += 1;
    }
}

int members_sorted(Store *st, Member **out, int cap) {
    int count = 0;
    int i = 0;
    while (i < MEMBER_LIMIT) {
        if (st->members[i].used) {
            if (count < cap) {
                out[count] = &st->members[i];
            }
            count += 1;
        }
        i += 1;
    }
    sort_members(out, count < cap ? count : cap);
    return count < cap ? count : cap;
}

int all_events_sorted(Store *st, Event **out, int cap) {
    int count = 0;
    int i = 0;
    while (i < EVENT_LIMIT) {
        if (st->events[i].used) {
            if (count < cap) {
                out[count] = &st->events[i];
            }
            count += 1;
        }
        i += 1;
    }
    sort_events(out, count < cap ? count : cap);
    return count < cap ? count : cap;
}

int events_for_member(Store *st, const char *mid, Event **out, int cap) {
    int count = 0;
    int i = 0;
    while (i < EVENT_LIMIT) {
        if (st->events[i].used && strcmp(st->events[i].mid, mid) == 0) {
            if (count < cap) {
                out[count] = &st->events[i];
            }
            count += 1;
        }
        i += 1;
    }
    sort_events(out, count < cap ? count : cap);
    return count < cap ? count : cap;
}

void push_history(Store *st, const HistoryEntry *entry) {
    if (st->history_count >= HISTORY_LIMIT) {
        memmove(&st->history[0], &st->history[1],
                sizeof(HistoryEntry) * (size_t)(HISTORY_LIMIT - 1));
        st->history_count = HISTORY_LIMIT - 1;
    }
    st->history[st->history_count] = *entry;
    st->history_count += 1;
}
