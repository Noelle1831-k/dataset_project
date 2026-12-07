#include "app.h"

Room *store_room(Store *store, long long room_id) {
    int index = 0;
    while (index < store->room_count) {
        if (store->rooms[index].room_id == room_id) {
            return &store->rooms[index];
        }
        index += 1;
    }
    return NULL;
}

Booking *store_booking(Store *store, long long booking_id) {
    int index = 0;
    while (index < store->booking_count) {
        if (store->bookings[index].booking_id == booking_id) {
            return &store->bookings[index];
        }
        index += 1;
    }
    return NULL;
}

int store_put_room(Store *store, const Room *room) {
    Room *existing = store_room(store, room->room_id);
    if (existing != NULL) {
        existing->capacity = room->capacity;
        existing->rate = room->rate;
        return 1;
    }
    if (store->room_count >= MAX_ROOMS) {
        return 0;
    }
    store->rooms[store->room_count] = *room;
    store->room_count += 1;
    return 1;
}

int store_put_booking(Store *store, const Booking *booking) {
    Booking *existing = store_booking(store, booking->booking_id);
    if (existing != NULL) {
        *existing = *booking;
        return 1;
    }
    if (store->booking_count >= MAX_BOOKINGS) {
        return 0;
    }
    store->bookings[store->booking_count] = *booking;
    store->booking_count += 1;
    return 1;
}

int store_remove_booking(Store *store, long long booking_id) {
    int index = 0;
    while (index < store->booking_count) {
        if (store->bookings[index].booking_id == booking_id) {
            int move_index = index;
            while (move_index + 1 < store->booking_count) {
                store->bookings[move_index] = store->bookings[move_index + 1];
                move_index += 1;
            }
            store->booking_count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_remove_room(Store *store, long long room_id) {
    int index = 0;
    while (index < store->room_count) {
        if (store->rooms[index].room_id == room_id) {
            int move_index = index;
            while (move_index + 1 < store->room_count) {
                store->rooms[move_index] = store->rooms[move_index + 1];
                move_index += 1;
            }
            store->room_count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

long long store_room_count(const Store *store) {
    return (long long)store->room_count;
}

long long store_booking_count(const Store *store) {
    return (long long)store->booking_count;
}
