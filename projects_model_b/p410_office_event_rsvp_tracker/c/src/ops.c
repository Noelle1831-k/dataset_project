#include "common.h"

static int status_value(const char *status) {
    if (strcmp(status, "yes") == 0) {
        return 2;
    }
    if (strcmp(status, "wait") == 0) {
        return 1;
    }
    return 0;
}

StatusCode ops_create(Registry *registry, const char *id, int64_t capacity) {
    return reg_create(registry, id, capacity);
}

StatusCode ops_rsvp(Registry *registry, const char *id, const char *guest,
                    const char *status, Event *snapshot, bool *has_snapshot) {
    *has_snapshot = false;
    Event *event = reg_find(registry, id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    int slot = dom_find_guest(event, guest);
    const bool was_yes = slot >= 0 && event->guests[slot].status == 2;
    if (status_value(status) == 2 && !was_yes && dom_confirmed_full(event)) {
        return ST_FULL;
    }
    if (slot < 0 && event->n >= MAX_GUESTS) {
        return ST_FULL;
    }
    *snapshot = *event;
    *has_snapshot = true;
    if (slot < 0) {
        slot = event->n++;
        snprintf(event->guests[slot].guest, ID_SIZE, "%s", guest);
    }
    event->guests[slot].status = status_value(status);
    return ST_OK;
}

StatusCode ops_cancel(Registry *registry, const char *id, const char *guest,
                      Event *snapshot, bool *has_snapshot) {
    *has_snapshot = false;
    Event *event = reg_find(registry, id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    int slot = dom_find_guest(event, guest);
    if (slot < 0) {
        return ST_NOT_FOUND;
    }
    *snapshot = *event;
    *has_snapshot = true;
    if (slot + 1 < event->n) {
        memmove(&event->guests[slot], &event->guests[slot + 1],
                sizeof(Reservation) * (size_t)(event->n - slot - 1));
    }
    event->n--;
    return ST_OK;
}
