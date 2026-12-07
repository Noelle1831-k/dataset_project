#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

struct RankRow {
    string id;
    long long num;
    long long score;
};

long long roomRevenue(const HotelState &hotel, const Room &room) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        const Booking &booking = hotel.bookings[i];
        if (booking.room != room.id) {
            continue;
        }
        if (booking.state != "CLOSED") {
            continue;
        }
        total += booking.nights * booking.price;
    }
    return total;
}

long long roomNights(const HotelState &hotel, const Room &room) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        const Booking &booking = hotel.bookings[i];
        if (booking.room != room.id) {
            continue;
        }
        if (booking.state != "CLOSED") {
            continue;
        }
        total += booking.nights;
    }
    return total;
}

long long roomRating(const HotelState &hotel, const Room &room) {
    long long total = 0;
    long long count = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        const Booking &booking = hotel.bookings[i];
        if (booking.room != room.id) {
            continue;
        }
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

long long roomNumber(const string &rid) {
    long long digits = 0;
    bool any = false;
    for (size_t i = 0; i < rid.size(); ++i) {
        char ch = rid[i];
        if (ch >= '0' && ch <= '9') {
            digits = digits * 10 + static_cast<long long>(ch - '0');
            any = true;
        }
    }
    if (!any) {
        return 0;
    }
    return digits;
}

static long long scoreFor(const HotelState &hotel, const Room &room, const string &key) {
    if (key == "revenue") {
        return roomRevenue(hotel, room);
    }
    if (key == "nights") {
        return roomNights(hotel, room);
    }
    return roomRating(hotel, room);
}

static vector<RankRow> buildRows(const HotelState &hotel, const string &key) {
    vector<RankRow> rows;
    for (size_t i = 0; i < hotel.rooms.size(); ++i) {
        RankRow row;
        row.id = hotel.rooms[i].id;
        row.num = roomNumber(hotel.rooms[i].id);
        row.score = scoreFor(hotel, hotel.rooms[i], key);
        rows.push_back(row);
    }
    return rows;
}

static void sortRows(vector<RankRow> &rows) {
    size_t pos = 0;
    while (pos < rows.size()) {
        size_t scan = pos + 1;
        while (scan < rows.size()) {
            RankRow left = rows[pos];
            RankRow right = rows[scan];
            bool swap = false;
            if (right.score > left.score) {
                swap = true;
            } else if (right.score == left.score) {
                if (right.num < left.num) {
                    swap = true;
                } else if (right.num == left.num && right.id < left.id) {
                    swap = true;
                }
            }
            if (swap) {
                rows[pos] = right;
                rows[scan] = left;
            }
            scan += 1;
        }
        pos += 1;
    }
}

vector<string> doRank(HotelState &hotel, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    string key = tokens[1];
    if (key != "revenue" && key != "nights" && key != "rating") {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long k = 0;
    if (!parseUint(tokens[2], k)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (k < 1 || k > 40) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<RankRow> rows = buildRows(hotel, key);
    sortRows(rows);
    long long limit = k;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    for (long long pos = 0; pos < limit; ++pos) {
        const RankRow &row = rows[static_cast<size_t>(pos)];
        lines.push_back("RANK " + to_string(pos + 1) + " " + key + " " + row.id + " " +
                        to_string(row.score));
    }
    return lines;
}

}  // namespace app
