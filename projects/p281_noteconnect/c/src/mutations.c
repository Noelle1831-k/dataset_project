#include "app.h"

void add_note(Store *store, History *history, int id, const char *title, const char *tag, int score) {
    if (store_find(store, id) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (!store_add_note(store, id, title, tag, score)) {
        printf("ERR FULL\n");
        return;
    }
    Action action;
    action_init(&action, "ADD", id);
    history_push(history, &action);
    printf("OK ADD %d\n", id);
}

void update_note(Store *store, History *history, int id, const char *title, const char *tag, int score) {
    Note *note = store_find(store, id);
    if (note == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Action action;
    action_init(&action, "UPDATE", id);
    copy_text(action.title, note->title);
    copy_text(action.tag, note->tag);
    action.score = note->score;
    history_push(history, &action);
    copy_text(note->title, title);
    copy_text(note->tag, tag);
    note->score = score;
    printf("OK UPDATE %d\n", id);
}

void delete_note(Store *store, History *history, int id) {
    Note *note = store_find(store, id);
    if (note == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    char title[MAX_TEXT + 1];
    char tag[MAX_TEXT + 1];
    int score = note->score;
    copy_text(title, note->title);
    copy_text(tag, note->tag);
    int removed[MAX_NOTES];
    int removed_count = 0;
    store_remove_note(store, id, removed, &removed_count);
    Action action;
    action_init(&action, "DELETE", id);
    copy_text(action.title, title);
    copy_text(action.tag, tag);
    action.score = score;
    action.neighbor_count = removed_count;
    int index = 0;
    while (index < removed_count) {
        action.neighbors[index] = removed[index];
        index += 1;
    }
    history_push(history, &action);
    printf("OK DELETE %d %d\n", id, removed_count);
}

void link_notes(Store *store, History *history, int first, int second) {
    if (store_find(store, first) == NULL || store_find(store, second) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (first == second) {
        printf("ERR SELF\n");
        return;
    }
    if (store_has_link(store, first, second)) {
        printf("ERR LINK_EXISTS\n");
        return;
    }
    if (!store_add_link(store, first, second)) {
        printf("ERR FULL\n");
        return;
    }
    Action action;
    action_init(&action, "LINK", 0);
    action.a = first;
    action.b = second;
    history_push(history, &action);
    printf("OK LINK %d %d\n", first, second);
}

void unlink_notes(Store *store, History *history, int first, int second) {
    if (store_find(store, first) == NULL || store_find(store, second) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (first == second) {
        printf("ERR SELF\n");
        return;
    }
    if (!store_has_link(store, first, second)) {
        printf("ERR NO_LINK\n");
        return;
    }
    if (!store_remove_link(store, first, second)) {
        printf("ERR NO_LINK\n");
        return;
    }
    Action action;
    action_init(&action, "UNLINK", 0);
    action.a = first;
    action.b = second;
    history_push(history, &action);
    printf("OK UNLINK %d %d\n", first, second);
}

void undo(Store *store, History *history) {
    Action action;
    if (!history_pop(history, &action)) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    if (strcmp(action.kind, "ADD") == 0) {
        int removed[MAX_NOTES];
        int removed_count = 0;
        store_remove_note(store, action.id, removed, &removed_count);
        printf("OK UNDO ADD %d\n", action.id);
        return;
    }
    if (strcmp(action.kind, "UPDATE") == 0) {
        Note *note = store_find(store, action.id);
        if (note != NULL) {
            copy_text(note->title, action.title);
            copy_text(note->tag, action.tag);
            note->score = action.score;
        }
        printf("OK UNDO UPDATE %d\n", action.id);
        return;
    }
    if (strcmp(action.kind, "DELETE") == 0) {
        store_add_note(store, action.id, action.title, action.tag, action.score);
        int index = 0;
        while (index < action.neighbor_count) {
            store_add_link(store, action.id, action.neighbors[index]);
            index += 1;
        }
        printf("OK UNDO DELETE %d\n", action.id);
        return;
    }
    if (strcmp(action.kind, "LINK") == 0) {
        store_remove_link(store, action.a, action.b);
        printf("OK UNDO LINK %d %d\n", action.a, action.b);
        return;
    }
    store_add_link(store, action.a, action.b);
    printf("OK UNDO UNLINK %d %d\n", action.a, action.b);
}
