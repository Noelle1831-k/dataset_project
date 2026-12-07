#include "app.h"

static bool grow_actions(History *history) {
    int next = history->capacity * 2;
    HistoryEntry *mem = (HistoryEntry *)realloc(
        history->actions, (size_t)next * sizeof(HistoryEntry));
    if (mem == NULL) {
        return false;
    }
    history->actions = mem;
    history->capacity = next;
    return true;
}

static bool grow_events(History *history) {
    int next = history->event_capacity * 2;
    Event *mem = (Event *)realloc(history->events,
                                  (size_t)next * sizeof(Event));
    if (mem == NULL) {
        return false;
    }
    history->events = mem;
    history->event_capacity = next;
    return true;
}

void history_init(History *history) {
    history->depth = 0;
    history->capacity = 8;
    history->actions = (HistoryEntry *)malloc(
        (size_t)history->capacity * sizeof(HistoryEntry));
    history->event_count = 0;
    history->event_capacity = 8;
    history->events = (Event *)malloc((size_t)history->event_capacity *
                                      sizeof(Event));
}

void history_free(History *history) {
    free(history->actions);
    free(history->events);
    history->actions = NULL;
    history->events = NULL;
}

void history_record(History *history, const char *action, const char *aid,
                    const Alert *saved, int old_severity, int old_score) {
    if (history->depth >= history->capacity) {
        if (!grow_actions(history)) {
            return;
        }
    }
    HistoryEntry *entry = &history->actions[history->depth];
    memset(entry, 0, sizeof(HistoryEntry));
    snprintf(entry->action, STATUS_LEN, "%s", action);
    snprintf(entry->aid, ID_LEN, "%s", aid);
    entry->old_severity = old_severity;
    entry->old_score = old_score;
    entry->has_saved = saved != NULL;
    if (saved != NULL) {
        entry->saved = *saved;
    }
    history->depth += 1;
    if (history->event_count >= history->event_capacity) {
        if (!grow_events(history)) {
            return;
        }
    }
    Event *event = &history->events[history->event_count];
    snprintf(event->action, STATUS_LEN, "%s", action);
    snprintf(event->aid, ID_LEN, "%s", aid);
    history->event_count += 1;
}

bool history_undo(History *history, Store *store, char *action, char *aid) {
    if (history->depth <= 0) {
        return false;
    }
    history->depth -= 1;
    HistoryEntry *entry = &history->actions[history->depth];
    snprintf(action, STATUS_LEN, "%s", entry->action);
    snprintf(aid, ID_LEN, "%s", entry->aid);
    if (strcmp(entry->action, "ADD") == 0) {
        int index = store_find(store, entry->aid);
        if (index >= 0) {
            store_remove_at(store, index);
        }
    } else if (strcmp(entry->action, "UPDATE") == 0) {
        int index = store_find(store, entry->aid);
        if (index >= 0) {
            store->items[index].severity = entry->old_severity;
            store->items[index].score = entry->old_score;
        }
    } else if (strcmp(entry->action, "MITIGATE") == 0) {
        int index = store_find(store, entry->aid);
        if (index >= 0) {
            snprintf(store->items[index].status, STATUS_LEN, "%s", "ACTIVE");
        }
    } else if (strcmp(entry->action, "DEL") == 0 && entry->has_saved) {
        store_put(store, &entry->saved);
    }
    return true;
}

void history_log(const History *history) {
    printf("LOG %d\n", history->event_count);
    int seq = 0;
    while (seq < history->event_count) {
        seq += 1;
        printf("EVT %d %s %s\n", seq, history->events[seq - 1].action,
               history->events[seq - 1].aid);
    }
}
