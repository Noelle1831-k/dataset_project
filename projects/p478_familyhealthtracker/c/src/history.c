#include "app.h"

static void copy_text(char *dest, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dest, src, length);
    dest[length] = '\0';
}

static void remove_vital(Store *st, int seq) {
    int i = 0;
    while (i < VITAL_LIMIT) {
        if (st->vitals[i].used && st->vitals[i].seq == seq) {
            st->vitals[i].used = false;
            st->vital_count -= 1;
            return;
        }
        i += 1;
    }
}

static Member *empty_member(Store *st) {
    int i = 0;
    while (i < MEMBER_LIMIT) {
        if (!st->members[i].used) {
            return &st->members[i];
        }
        i += 1;
    }
    return NULL;
}

void undo_last(Store *st) {
    HistoryEntry entry;
    Member *member = NULL;
    Goal *goal = NULL;
    Event *event = NULL;
    if (st->history_count == 0) {
        printf("ERR E_EMPTY\n");
        return;
    }
    st->history_count -= 1;
    entry = st->history[st->history_count];
    if (strcmp(entry.type, "M_ADD") == 0) {
        member = find_member(st, entry.mid);
        if (member != NULL) {
            member->used = false;
            st->member_count -= 1;
        }
    } else if (strcmp(entry.type, "M_SET") == 0) {
        member = find_member(st, entry.mid);
        if (member != NULL) {
            copy_text(member->name, 17, entry.name);
            member->age = entry.old_age;
        }
    } else if (strcmp(entry.type, "M_DEL") == 0) {
        member = empty_member(st);
        if (member != NULL) {
            copy_text(member->id, 17, entry.mid);
            copy_text(member->name, 17, entry.name);
            member->age = entry.age;
            member->used = true;
            st->member_count += 1;
        }
    } else if (strcmp(entry.type, "V_ADD") == 0) {
        remove_vital(st, entry.seq);
    } else if (strcmp(entry.type, "G_SET") == 0) {
        goal = find_goal(st, entry.mid, entry.kind);
        if (entry.had_old && goal != NULL) {
            goal->target = entry.old_target;
            goal->deadline = entry.old_deadline;
        } else if (goal != NULL) {
            goal->used = false;
            st->goal_count -= 1;
        }
    } else if (strcmp(entry.type, "E_ADD") == 0) {
        event = find_event(st, entry.eid);
        if (event != NULL) {
            event->used = false;
            st->event_count -= 1;
        }
    } else if (strcmp(entry.type, "E_DONE") == 0) {
        event = find_event(st, entry.eid);
        if (event != NULL) {
            event->done = false;
            event->done_day = -1;
        }
    }
    printf("OK UNDO %s\n", entry.type);
}
