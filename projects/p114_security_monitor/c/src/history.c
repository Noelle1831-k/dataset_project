#include "app.h"

static int push_history(Engine *engine, int kind, int index, int created,
                        const Event *old_event) {
    HistoryEntry *entry = NULL;
    if (!history_capacity(engine)) {
        return 0;
    }
    entry = &engine->history[engine->history_count];
    memset(entry, 0, sizeof(HistoryEntry));
    entry->kind = kind;
    entry->index = index;
    entry->created = created;
    if (old_event != NULL) {
        entry->old_event = *old_event;
    }
    engine->history_count += 1;
    return 1;
}

int record_event_add(Engine *engine, int index) {
    return push_history(engine, HISTORY_EVENT, index, 1, NULL);
}

int record_event_update(Engine *engine, int index, const Event *old_event) {
    return push_history(engine, HISTORY_EVENT, index, 0, old_event);
}

int record_rule_add(Engine *engine, int index) {
    return push_history(engine, HISTORY_RULE, index, 0, NULL);
}

int record_scan(Engine *engine, int first_alert) {
    return push_history(engine, HISTORY_SCAN, first_alert, 0, NULL);
}

int record_ack(Engine *engine, int index) {
    return push_history(engine, HISTORY_ACK, index, 0, NULL);
}

const char *undo_last(Engine *engine) {
    HistoryEntry entry;
    if (engine->history_count == 0) {
        return NULL;
    }
    engine->history_count -= 1;
    entry = engine->history[engine->history_count];
    if (entry.kind == HISTORY_EVENT) {
        if (entry.created) {
            remove_event(engine, entry.index);
        } else {
            engine->events[entry.index] = entry.old_event;
        }
        return "event";
    }
    if (entry.kind == HISTORY_RULE) {
        remove_rule(engine, entry.index);
        return "rule";
    }
    if (entry.kind == HISTORY_SCAN) {
        engine->alert_count = entry.index;
        return "scan";
    }
    if (entry.kind == HISTORY_ACK) {
        engine->alerts[entry.index].acked = 0;
        return "ack";
    }
    return NULL;
}
