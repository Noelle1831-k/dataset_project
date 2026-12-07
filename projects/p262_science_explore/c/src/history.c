#include "app.h"

void record_action(Store *store, const char *kind, const char *ident,
                   int cost, int quality, int runs, int last, int field) {
    if (store->history_count >= MAX_HISTORY) {
        memmove(&store->history[0], &store->history[1],
                sizeof(Action) * (MAX_HISTORY - 1));
        store->history_count -= 1;
    }
    Action *action = &store->history[store->history_count];
    memset(action, 0, sizeof(Action));
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    snprintf(action->id, sizeof(action->id), "%s", ident);
    action->cost = cost;
    action->quality = quality;
    action->runs = runs;
    action->last = last;
    action->field = field;
    store->history_count += 1;
}

void undo_last(Store *store, char *out, size_t cap) {
    if (store->history_count == 0) {
        out_append(out, cap, "ERR EMPTY");
        return;
    }
    store->history_count -= 1;
    Action action = store->history[store->history_count];
    Item *item = find_item(store, action.id);
    if (strcmp(action.kind, "ADD") == 0) {
        if (item == NULL) {
            out_append(out, cap, "ERR NOTFOUND");
            return;
        }
        remove_item(store, action.id);
    } else if (strcmp(action.kind, "DEL") == 0) {
        if (item != NULL) {
            out_append(out, cap, "ERR EXISTS");
            return;
        }
        Item fresh;
        memset(&fresh, 0, sizeof(Item));
        snprintf(fresh.id, sizeof(fresh.id), "%s", action.id);
        fresh.field = action.field;
        fresh.cost = action.cost;
        fresh.quality = action.quality;
        fresh.runs = action.runs;
        fresh.last = action.last;
        add_item(store, &fresh);
    } else if (strcmp(action.kind, "SET") == 0) {
        if (item == NULL) {
            out_append(out, cap, "ERR NOTFOUND");
            return;
        }
        item->cost = action.cost;
        item->quality = action.quality;
    } else if (strcmp(action.kind, "RUN") == 0) {
        if (item == NULL) {
            out_append(out, cap, "ERR NOTFOUND");
            return;
        }
        item->runs = action.runs;
        item->last = action.last;
    }
    out_append(out, cap, "UNDO %s %s", action.kind, action.id);
}
