#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

long long totalWages(const HotelState &hotel) {
    long long total = 0;
    for (size_t i = 0; i < hotel.staff.size(); ++i) {
        total += hotel.staff[i].wage;
    }
    return total;
}

long long averageRatingX100(const HotelState &hotel) {
    long long total = 0;
    long long count = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        const Booking &booking = hotel.bookings[i];
        if (booking.state != "CLOSED") {
            continue;
        }
        if (booking.rating <= 0) {
            continue;
        }
        total += booking.rating;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    return (total * 100) / count;
}

long long medianRatingX100(const HotelState &hotel) {
    vector<long long> values;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        const Booking &booking = hotel.bookings[i];
        if (booking.state != "CLOSED") {
            continue;
        }
        if (booking.rating <= 0) {
            continue;
        }
        values.push_back(booking.rating);
    }
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t n = values.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid] * 100;
    }
    return (values[mid - 1] + values[mid]) * 100 / 2;
}

long long occupancyPct(const HotelState &hotel) {
    if (hotel.rooms.empty()) {
        return 0;
    }
    long long rooms = static_cast<long long>(hotel.rooms.size());
    return (hotel.occupiedCount() * 100) / rooms;
}

long long totalNights(const HotelState &hotel) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        if (hotel.bookings[i].state == "CLOSED") {
            total += hotel.bookings[i].nights;
        }
    }
    return total;
}

vector<string> doStats(HotelState &hotel) {
    vector<string> lines;
    string line = "STATS rooms=" + to_string(hotel.rooms.size()) +
                  " occupied=" + to_string(hotel.occupiedCount()) +
                  " revenue=" + to_string(hotel.revenue) +
                  " bookings=" + to_string(hotel.bookings.size()) +
                  " pending=" + to_string(pendingBookingCount(hotel)) +
                  " open=" + to_string(openBookingCount(hotel)) +
                  " closed=" + to_string(closedBookingCount(hotel)) +
                  " rating=" + to_string(averageRatingX100(hotel)) +
                  " median=" + to_string(medianRatingX100(hotel)) +
                  " occ=" + to_string(occupancyPct(hotel)) +
                  " nights=" + to_string(totalNights(hotel)) +
                  " staff=" + to_string(hotel.staff.size()) +
                  " wages=" + to_string(totalWages(hotel));
    lines.push_back(line);
    return lines;
}

vector<string> doState(HotelState &hotel, History &history) {
    vector<string> lines;
    string line = "STATE rooms=" + to_string(hotel.rooms.size()) +
                  " free=" + to_string(hotel.freeRoomCount()) +
                  " pending=" + to_string(pendingBookingCount(hotel)) +
                  " open=" + to_string(openBookingCount(hotel)) +
                  " revenue=" + to_string(hotel.revenue) +
                  " capital=" + to_string(hotel.capital) +
                  " staff=" + to_string(hotel.staff.size()) +
                  " undo=" + to_string(history.depth()) +
                  " last=" + history.lastLabel();
    lines.push_back(line);
    return lines;
}

}  // namespace app
