#include "app.h"

const char *add_session(Store *store, History *history, int ident,
                        const int *notes, int length) {
    if (store_has(store, ident)) {
        return "ID_EXISTS";
    }
    if (!store_insert(store, ident, notes, length)) {
        return "ID_EXISTS";
    }
    history_push(history, "ADD", ident, NULL, 0, 0);
    return NULL;
}

const char *update_session(Store *store, History *history, int ident,
                           const int *notes, int length) {
    Session *session = store_get(store, ident);
    int previous[NOTE_LIMIT];
    int previous_length;
    int index;
    if (session == NULL) {
        return "NO_ID";
    }
    previous_length = session->length;
    for (index = 0; index < previous_length; index += 1) {
        previous[index] = session->notes[index];
    }
    if (!store_update(store, ident, notes, length)) {
        return "NO_ID";
    }
    history_push(history, "UPDATE", ident, previous, previous_length, 1);
    return NULL;
}

const char *delete_session(Store *store, History *history, int ident) {
    int previous[NOTE_LIMIT];
    int previous_length = 0;
    if (!store_remove(store, ident, previous, &previous_length)) {
        return "NO_ID";
    }
    history_push(history, "DELETE", ident, previous, previous_length, 1);
    return NULL;
}
