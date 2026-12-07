#include "app.h"

typedef struct {
    char id[ID_LEN];
    long long num;
    long long score;
} RankRow;

long long room_revenue(const HotelState *hotel, const Room *room) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        const Booking *booking = &hotel->bookings[i];
        if (strcmp(booking->room, room->id) != 0) {
            continue;
        }
        if (booking->state != BOOK_CLOSED) {
            continue;
        }
        total += booking->nights * booking->price;
    }
    return total;
}

long long room_nights(const HotelState *hotel, const Room *room) {
    long long total = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        const Booking *booking = &hotel->bookings[i];
        if (strcmp(booking->room, room->id) != 0) {
            continue;
        }
        if (booking->state != BOOK_CLOSED) {
            continue;
        }
        total += booking->nights;
    }
    return total;
}

long long room_rating(const HotelState *hotel, const Room *room) {
    long long total = 0;
    long long count = 0;
    for (int i = 0; i < hotel->bookingCount; ++i) {
        const Booking *booking = &hotel->bookings[i];
        if (strcmp(booking->room, room->id) != 0) {
            continue;
        }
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

long long room_number(const char *rid) {
    long long digits = 0;
    bool any = false;
    for (int i = 0; rid[i] != '\0'; ++i) {
        char ch = rid[i];
        if (ch >= '0' && ch <= '9') {
            digits = digits * 10 + (long long)(ch - '0');
            any = true;
        }
    }
    if (!any) {
        return 0;
    }
    return digits;
}

static long long score_for(const HotelState *hotel, const Room *room, const char *key) {
    if (strcmp(key, "revenue") == 0) {
        return room_revenue(hotel, room);
    }
    if (strcmp(key, "nights") == 0) {
        return room_nights(hotel, room);
    }
    return room_rating(hotel, room);
}

static int build_rows(const HotelState *hotel, const char *key, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < hotel->roomCount; ++i) {
        const Room *room = &hotel->rooms[i];
        RankRow *row = &rows[count];
        strcpy(row->id, room->id);
        row->num = room_number(room->id);
        row->score = score_for(hotel, room, key);
        count += 1;
    }
    return count;
}

static void sort_rows(RankRow *rows, int count) {
    int pos = 0;
    while (pos < count) {
        int scan = pos + 1;
        while (scan < count) {
            RankRow left = rows[pos];
            RankRow right = rows[scan];
            bool swap = false;
            if (right.score > left.score) {
                swap = true;
            } else if (right.score == left.score) {
                if (right.num < left.num) {
                    swap = true;
                } else if (right.num == left.num && strcmp(right.id, left.id) < 0) {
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

void do_rank(HotelState *hotel, Token *tokens, int ntok, Out *out) {
    char buf[OUT_LINE_LEN];
    if (ntok != 3) {
        out_add(out, "ERR ARG");
        return;
    }
    const char *key = tokens[1];
    if (strcmp(key, "revenue") != 0 && strcmp(key, "nights") != 0 &&
        strcmp(key, "rating") != 0) {
        out_add(out, "ERR ARG");
        return;
    }
    long long k = 0;
    if (!parse_uint(tokens[2], &k)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (k < 1 || k > MAX_ROOMS) {
        out_add(out, "ERR ARG");
        return;
    }
    RankRow rows[MAX_ROOMS];
    int count = build_rows(hotel, key, rows);
    sort_rows(rows, count);
    long long limit = k;
    if (limit > (long long)count) {
        limit = (long long)count;
    }
    for (long long pos = 0; pos < limit; ++pos) {
        const RankRow *row = &rows[(int)pos];
        snprintf(buf, sizeof(buf), "RANK %lld %s %s %lld", pos + 1, key, row->id,
                 row->score);
        out_add(out, buf);
    }
}
