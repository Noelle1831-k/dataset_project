#include "app.h"

static void history_push(History *history, const HistoryEntry *entry) {
    if (history->count >= MAX_HISTORY) {
        int index = 0;
        while (index + 1 < history->count) {
            history->entries[index] = history->entries[index + 1];
            index += 1;
        }
        history->count -= 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

void history_capture_room(History *history, const Store *store, long long room_id) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = HISTORY_ROOM;
    entry.room_before.room_id = room_id;
    const Room *room = store_room((Store *)store, room_id);
    if (room != NULL) {
        entry.room_existed = 1;
        entry.room_before = *room;
    }
    history_push(history, &entry);
}

static void capture_booking(History *history, const Store *store, long long booking_id,
                            int action) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.action = action;
    entry.booking_before.booking_id = booking_id;
    const Booking *booking = store_booking((Store *)store, booking_id);
    if (booking != NULL) {
        entry.booking_existed = 1;
        entry.booking_before = *booking;
    }
    history_push(history, &entry);
}

void history_capture_book(History *history, const Store *store, long long booking_id) {
    capture_booking(history, store, booking_id, HISTORY_BOOK);
}

void history_capture_cancel(History *history, const Store *store, long long booking_id) {
    capture_booking(history, store, booking_id, HISTORY_CANCEL);
}

void history_capture_move(History *history, const Store *store, long long booking_id) {
    capture_booking(history, store, booking_id, HISTORY_MOVE);
}

void history_discard(History *history) {
    if (history->count > 0) {
        history->count -= 1;
    }
}

const char *history_undo(History *history, Store *store) {
    if (history->count <= 0) {
        return NULL;
    }
    history->count -= 1;
    const HistoryEntry *entry = &history->entries[history->count];
    const char *action = NULL;
    if (entry->action == HISTORY_ROOM) {
        action = "ROOM";
        if (entry->room_existed) {
            if (store_put_room(store, &entry->room_before) == 0) {
                return NULL;
            }
        } else {
            store_remove_room(store, entry->room_before.room_id);
        }
    } else if (entry->action == HISTORY_BOOK) {
        action = "BOOK";
        if (entry->booking_existed) {
            store_put_booking(store, &entry->booking_before);
        } else {
            store_remove_booking(store, entry->booking_before.booking_id);
        }
    } else if (entry->action == HISTORY_CANCEL) {
        action = "CANCEL";
        store_put_booking(store, &entry->booking_before);
    } else if (entry->action == HISTORY_MOVE) {
        action = "MOVE";
        store_put_booking(store, &entry->booking_before);
    }
    return action;
}
