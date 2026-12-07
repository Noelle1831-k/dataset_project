#include "app.hpp"

#include <algorithm>

UsageRow room_usage(const Store &store, long long room_id) {
    UsageRow usage;
    usage.minutes = 0;
    usage.revenue = 0;
    usage.bookings = 0;
    for (const Booking &booking : store.room_bookings(room_id)) {
        usage.minutes += booking.end - booking.start;
        usage.revenue += booking.price;
        usage.bookings += 1;
    }
    return usage;
}

std::vector<Booking> query_bookings(const Store &store, long long room_id,
                                    long long start, long long end) {
    std::vector<Booking> selected;
    for (const Booking &booking : store.room_bookings(room_id)) {
        if (booking.start < end && start < booking.end) {
            selected.push_back(booking);
        }
    }
    std::sort(selected.begin(), selected.end(),
              [](const Booking &left, const Booking &right) {
                  if (left.start != right.start) {
                      return left.start < right.start;
                  }
                  return left.booking_id < right.booking_id;
              });
    return selected;
}

std::vector<std::string> format_query(const std::vector<Booking> &rows) {
    std::vector<std::string> lines;
    lines.push_back("OK QUERY " + std::to_string(rows.size()));
    for (const Booking &booking : rows) {
        lines.push_back("B " + std::to_string(booking.booking_id) + " " +
                        std::to_string(booking.start) + " " +
                        std::to_string(booking.end) + " " +
                        std::to_string(booking.attendees) + " " +
                        std::to_string(booking.price));
    }
    return lines;
}
