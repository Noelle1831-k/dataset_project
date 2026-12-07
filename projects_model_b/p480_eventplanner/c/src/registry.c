#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_add_event(Registry *reg, const Event *event) {
    if (reg->nevents >= MAX_EVENTS) return -1;
    reg->events[reg->nevents++] = *event;
    reg->counters.events++;
    return 0;
}

int reg_add_vendor(Registry *reg, const Vendor *vendor) {
    if (reg->nvendors >= MAX_VENDORS) return -1;
    reg->vendors[reg->nvendors++] = *vendor;
    reg->counters.vendors++;
    return 0;
}

void reg_add_booking(Registry *reg, const Booking *booking) {
    if (reg->nbookings < MAX_BOOKINGS) reg->bookings[reg->nbookings++] = *booking;
    reg->counters.bookings++;
}

Event *reg_event(Registry *reg, const char *id) {
    for (int i = 0; i < reg->nevents; i++) if (strcmp(reg->events[i].id, id) == 0) return &reg->events[i];
    return NULL;
}

Vendor *reg_vendor(Registry *reg, const char *id) {
    for (int i = 0; i < reg->nvendors; i++) if (strcmp(reg->vendors[i].id, id) == 0) return &reg->vendors[i];
    return NULL;
}

int reg_is_booked(const Registry *reg, const char *eid, const char *vid) {
    for (int i = 0; i < reg->nbookings; i++)
        if (strcmp(reg->bookings[i].eid, eid) == 0 && strcmp(reg->bookings[i].vid, vid) == 0) return 1;
    return 0;
}

int reg_category_booked(const Registry *reg, const char *eid, int cat) {
    for (int i = 0; i < reg->nbookings; i++)
        if (strcmp(reg->bookings[i].eid, eid) == 0 && reg->bookings[i].cat == cat) return 1;
    return 0;
}

int64_t reg_spent(const Registry *reg, const char *eid) {
    int64_t total = 0;
    for (int i = 0; i < reg->nbookings; i++) if (strcmp(reg->bookings[i].eid, eid) == 0) total += reg->bookings[i].fee;
    return total;
}

void reg_snapshot(const Registry *reg, Frame *frame) {
    frame->nevents = reg->nevents;
    frame->nvendors = reg->nvendors;
    frame->nbookings = reg->nbookings;
    frame->counters = reg->counters;
}

void reg_restore(Registry *reg, const Frame *frame) {
    reg->nevents = frame->nevents;
    reg->nvendors = frame->nvendors;
    reg->nbookings = frame->nbookings;
    reg->counters = frame->counters;
}
