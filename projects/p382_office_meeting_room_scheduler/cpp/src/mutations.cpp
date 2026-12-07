#include "app.hpp"

std::string validate_interval(long long start, long long end) {
    if (start < 0 || end < 0 || start >= end || end > 1440) {
        return "TIME";
    }
    return "";
}

long long price_for(long long rate, long long duration) {
    return (rate * duration) / 60;
}

long long overlapping_booking(const Store &store, long long room_id,
                              long long start, long long end,
                              long long ignore_id) {
    for (const Booking &booking : store.room_bookings(room_id)) {
        if (booking.booking_id == ignore_id) {
            continue;
        }
        if (booking.start < end && start < booking.end) {
            return booking.booking_id;
        }
    }
    return -1;
}

MutationResult room_command(Store &store, long long room_id, long long capacity,
                            long long rate) {
    MutationResult result;
    if (room_id <= 0 || capacity < 1 || capacity > 1000 || rate < 0 || rate > 100000) {
        result.error = "RANGE";
        return result;
    }
    Room *existing = store.room(room_id);
    std::string kind = "NEW";
    if (existing != nullptr) {
        for (const Booking &booking : store.room_bookings(room_id)) {
            if (booking.attendees > capacity) {
                result.error = "CAPACITY";
                return result;
            }
        }
        existing->capacity = capacity;
        existing->rate = rate;
        kind = "UPDATE";
    } else {
        Room inserted;
        inserted.room_id = room_id;
        inserted.capacity = capacity;
        inserted.rate = rate;
        store.put_room(inserted);
    }
    result.action = "ROOM";
    result.line = "OK ROOM " + std::to_string(room_id) + " " +
                  std::to_string(capacity) + " " + std::to_string(rate) + " " +
                  kind;
    return result;
}

MutationResult book_command(Store &store, long long booking_id, long long room_id,
                            long long start, long long end, long long attendees) {
    MutationResult result;
    if (booking_id <= 0 || attendees <= 0) {
        result.error = "RANGE";
        return result;
    }
    if (store.booking(booking_id) != nullptr) {
        result.error = "DUP_BOOKING";
        return result;
    }
    Room *room = store.room(room_id);
    if (room == nullptr) {
        result.error = "ROOM_NOT_FOUND";
        return result;
    }
    std::string time_error = validate_interval(start, end);
    if (!time_error.empty()) {
        result.error = time_error;
        return result;
    }
    if (attendees > room->capacity) {
        result.error = "CAPACITY";
        return result;
    }
    if (overlapping_booking(store, room_id, start, end) != -1) {
        result.error = "OVERLAP";
        return result;
    }
    Booking booking;
    booking.booking_id = booking_id;
    booking.room_id = room_id;
    booking.start = start;
    booking.end = end;
    booking.attendees = attendees;
    booking.price = price_for(room->rate, end - start);
    store.put_booking(booking);
    result.action = "BOOK";
    result.line = "OK BOOK " + std::to_string(booking_id) + " " +
                  std::to_string(room_id) + " " + std::to_string(start) + " " +
                  std::to_string(end) + " " + std::to_string(booking.price);
    return result;
}

MutationResult cancel_command(Store &store, long long booking_id) {
    MutationResult result;
    if (booking_id <= 0) {
        result.error = "RANGE";
        return result;
    }
    if (store.booking(booking_id) == nullptr) {
        result.error = "BOOKING_NOT_FOUND";
        return result;
    }
    store.remove_booking(booking_id);
    result.action = "CANCEL";
    result.line = "OK CANCEL " + std::to_string(booking_id);
    return result;
}

MutationResult move_command(Store &store, long long booking_id, long long room_id,
                            long long start, long long end) {
    MutationResult result;
    if (booking_id <= 0) {
        result.error = "RANGE";
        return result;
    }
    Booking *booking = store.booking(booking_id);
    if (booking == nullptr) {
        result.error = "BOOKING_NOT_FOUND";
        return result;
    }
    Room *room = store.room(room_id);
    if (room == nullptr) {
        result.error = "ROOM_NOT_FOUND";
        return result;
    }
    std::string time_error = validate_interval(start, end);
    if (!time_error.empty()) {
        result.error = time_error;
        return result;
    }
    if (booking->attendees > room->capacity) {
        result.error = "CAPACITY";
        return result;
    }
    if (overlapping_booking(store, room_id, start, end, booking_id) != -1) {
        result.error = "OVERLAP";
        return result;
    }
    booking->room_id = room_id;
    booking->start = start;
    booking->end = end;
    booking->price = price_for(room->rate, end - start);
    result.action = "MOVE";
    result.line = "OK MOVE " + std::to_string(booking_id) + " " +
                  std::to_string(room_id) + " " + std::to_string(start) + " " +
                  std::to_string(end) + " " + std::to_string(booking->price);
    return result;
}
