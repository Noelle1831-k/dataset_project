#include "app.h"

static int intersects(const Booking *booking, long long start, long long end) {
    return booking->start < end && start < booking->end;
}

UsageRow room_usage(const Store *store, long long room_id) {
    UsageRow row;
    row.minutes = 0;
    row.revenue = 0;
    row.bookings = 0;
    int index = 0;
    while (index < store->booking_count) {
        const Booking *booking = &store->bookings[index];
        if (booking->room_id == room_id) {
            row.minutes += booking->end - booking->start;
            row.revenue += booking->price;
            row.bookings += 1;
        }
        index += 1;
    }
    return row;
}

void query_print(const Store *store, long long room_id, long long start, long long end) {
    Booking selected[MAX_BOOKINGS];
    int count = 0;
    int index = 0;
    while (index < store->booking_count) {
        const Booking *booking = &store->bookings[index];
        if (booking->room_id == room_id && intersects(booking, start, end)) {
            selected[count] = *booking;
            count += 1;
        }
        index += 1;
    }
    int outer = 1;
    while (outer < count) {
        Booking key = selected[outer];
        int inner = outer - 1;
        while (inner >= 0) {
            const Booking *left = &selected[inner];
            if (left->start < key.start) {
                break;
            }
            if (left->start == key.start && left->booking_id <= key.booking_id) {
                break;
            }
            selected[inner + 1] = selected[inner];
            inner -= 1;
        }
        selected[inner + 1] = key;
        outer += 1;
    }
    printf("OK QUERY %d\n", count);
    index = 0;
    while (index < count) {
        const Booking *booking = &selected[index];
        printf("B %lld %lld %lld %lld %lld\n", booking->booking_id, booking->start,
               booking->end, booking->attendees, booking->price);
        index += 1;
    }
}
