#include "app.h"

static void push_entry(App *app, const UndoEntry *entry) {
    if (app->history_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < app->history_count; i++) {
            app->history[i] = app->history[i + 1];
        }
        app->history_count--;
    }
    app->history[app->history_count] = *entry;
    app->history_count++;
}

void record_layer_add(App *app, const Layer *layer) {
    UndoEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = UNDO_LAYER;
    entry.id = layer->id;
    push_entry(app, &entry);
}

void record_elem_add(App *app, const Elem *elem) {
    UndoEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = UNDO_ELEM;
    entry.id = elem->id;
    push_entry(app, &entry);
}

void record_move(App *app, const Elem *elem, int ox, int oy) {
    UndoEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = UNDO_MOVE;
    entry.id = elem->id;
    entry.x = ox;
    entry.y = oy;
    push_entry(app, &entry);
}

void record_elem_del(App *app, const Elem *elem, int pos) {
    UndoEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = UNDO_DEL_ELEM;
    entry.elem = *elem;
    entry.pos = pos;
    push_entry(app, &entry);
}

void record_layer_del(App *app, const Layer *layer, int pos, const Elem *elems, const int *positions, int count) {
    UndoEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = UNDO_DEL_LAYER;
    entry.layer = *layer;
    entry.pos = pos;
    entry.removed_count = count;
    for (int i = 0; i < count && i < MAX_ELEMS; i++) {
        entry.removed[i] = elems[i];
        entry.removed_pos[i] = positions[i];
    }
    push_entry(app, &entry);
}

bool undo(App *app, char *label, size_t cap) {
    if (app->history_count == 0) {
        return false;
    }
    UndoEntry entry = app->history[app->history_count - 1];
    app->history_count--;
    if (entry.kind == UNDO_LAYER) {
        remove_layer(app, entry.id);
        snprintf(label, cap, "LAYER %d", entry.id);
        return true;
    }
    if (entry.kind == UNDO_ELEM) {
        remove_elem(app, entry.id);
        snprintf(label, cap, "ELEM %d", entry.id);
        return true;
    }
    if (entry.kind == UNDO_MOVE) {
        int idx = find_elem(app, entry.id);
        if (idx >= 0) {
            app->elems[idx].x = entry.x;
            app->elems[idx].y = entry.y;
        }
        snprintf(label, cap, "MOVE %d", entry.id);
        return true;
    }
    if (entry.kind == UNDO_DEL_ELEM) {
        insert_elem(app, entry.pos, &entry.elem);
        snprintf(label, cap, "DEL ELEM %d", entry.elem.id);
        return true;
    }
    if (entry.kind == UNDO_DEL_LAYER) {
        for (int i = 0; i < entry.removed_count; i++) {
            insert_elem(app, entry.removed_pos[i], &entry.removed[i]);
        }
        insert_layer(app, entry.pos, &entry.layer);
        snprintf(label, cap, "DEL LAYER %d", entry.layer.id);
        return true;
    }
    return false;
}

void handle_undo(App *app, int argc, char **argv, char *out, size_t cap) {
    (void)argv;
    if (argc != 1) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    char label[64];
    if (!undo(app, label, sizeof(label))) {
        snprintf(out, cap, "ERR EMPTY\n");
        return;
    }
    snprintf(out, cap, "OK UNDO %s\n", label);
}
