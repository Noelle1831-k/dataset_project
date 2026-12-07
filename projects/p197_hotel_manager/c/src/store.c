#include "app.h"

void hotel_reset(HotelState *hotel, long long roomCount, long long capital) {
    memset(hotel, 0, sizeof(HotelState));
    hotel->capital = capital;
    hotel->revenue = 0;
    hotel->guests = 0;
    hotel->nextBooking = 1;
    hotel->roomCount = 0;
    hotel->bookingCount = 0;
    hotel->staffCount = 0;
    for (long long i = 0; i < roomCount; ++i) {
        Room *room = &hotel->rooms[hotel->roomCount];
        snprintf(room->id, ID_LEN, "R%lld", i + 1);
        strcpy(room->klass, "STD");
        room->base = 100;
        room->state = ROOM_FREE;
        room->booking[0] = '\0';
        hotel->roomCount += 1;
    }
}

Room *find_room(HotelState *hotel, const char *rid) {
    for (int i = 0; i < hotel->roomCount; ++i) {
        if (strcmp(hotel->rooms[i].id, rid) == 0) {
            return &hotel->rooms[i];
        }
    }
    return NULL;
}

Booking *find_booking(HotelState *hotel, const char *bid) {
    for (int i = 0; i < hotel->bookingCount; ++i) {
        if (strcmp(hotel->bookings[i].id, bid) == 0) {
            return &hotel->bookings[i];
        }
    }
    return NULL;
}

Staff *find_staff(HotelState *hotel, const char *name) {
    for (int i = 0; i < hotel->staffCount; ++i) {
        if (strcmp(hotel->staff[i].name, name) == 0) {
            return &hotel->staff[i];
        }
    }
    return NULL;
}

long long occupied_count(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->roomCount; ++i) {
        if (hotel->rooms[i].state == ROOM_OCC) {
            total += 1;
        }
    }
    return total;
}

long long free_room_count(const HotelState *hotel) {
    long long total = 0;
    for (int i = 0; i < hotel->roomCount; ++i) {
        if (hotel->rooms[i].state != ROOM_OCC) {
            total += 1;
        }
    }
    return total;
}

long long nightly_price(const HotelState *hotel, const Room *room) {
    (void)hotel;
    long long mult = 100;
    if (strcmp(room->klass, "SUP") == 0) {
        mult = 160;
    } else if (strcmp(room->klass, "DLX") == 0) {
        mult = 240;
    }
    return (room->base * mult) / 100;
}
