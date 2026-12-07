#include "app.h"

long long total_wages(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->staffCount; ++i) {
        total += hotel->staff[i].wage;
    }
    return total;
}

long long average_rating_x100(const HotelState *hotel) {
    long long total = 0;
    long long count = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        const Booking *booking = &hotel->bookings[i];
        if (booking->state != BOOK_CLOSED) {
            continue;
        }
        if (booking->rating <= 0) {
            continue;
        }
        total += booking->rating;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    return (total * 100) / count;
}

long long median_rating_x100(const HotelState *hotel) {
    long long values[MAX_BOOKINGS];
    int count = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        const Booking *booking = &hotel->bookings[i];
        if (booking->state != BOOK_CLOSED) {
            continue;
        }
        if (booking->rating <= 0) {
            continue;
        }
        values[count] = booking->rating;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    for (int i = 1; i < count; ++i) {
        long long key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid] * 100;
    }
    return (values[mid - 1] + values[mid]) * 100 / 2;
}

long long occupancy_pct(const HotelState *hotel) {
    if (hotel->roomCount == 0) {
        return 0;
    }
    return (occupied_count(hotel) * 100) / hotel->roomCount;
}

long long total_nights(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (hotel->bookings[i].state == BOOK_CLOSED) {
            total += hotel->bookings[i].nights;
        }
    }
    return total;
}

void do_stats(HotelState *hotel, Out *out) {
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "STATS rooms=%d occupied=%lld revenue=%lld bookings=%d pending=%lld "
             "open=%lld closed=%lld rating=%lld median=%lld occ=%lld nights=%lld "
             "staff=%d wages=%lld",
             hotel->roomCount, occupied_count(hotel), hotel->revenue,
             hotel->bookingCount, pending_booking_count(hotel),
             open_booking_count(hotel), closed_booking_count(hotel),
             average_rating_x100(hotel), median_rating_x100(hotel),
             occupancy_pct(hotel), total_nights(hotel), hotel->staffCount,
             total_wages(hotel));
    out_add(out, buf);
}

void do_state(HotelState *hotel, History *history, Out *out) {
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "STATE rooms=%d free=%lld pending=%lld open=%lld revenue=%lld "
             "capital=%lld staff=%d undo=%d last=%s",
             hotel->roomCount, free_room_count(hotel),
             pending_booking_count(hotel), open_booking_count(hotel),
             hotel->revenue, hotel->capital, hotel->staffCount,
             history_depth(history), history_last(history));
    out_add(out, buf);
}
