#include "common.h"

void dom_make_event(Event *event, const char *id, int64_t capacity, int seq) {
    memset(event, 0, sizeof(*event));
    snprintf(event->id, sizeof(event->id), "%s", id);
    event->capacity = capacity;
    event->seq = seq;
    event->n = 0;
}

int dom_find_guest(const Event *event, const char *guest) {
    for (int index = 0; index < event->n; index++) {
        if (strcmp(event->guests[index].guest, guest) == 0) {
            return index;
        }
    }
    return -1;
}

int64_t dom_yes_count(const Event *event) {
    int64_t yes = 0;
    for (int index = 0; index < event->n; index++) {
        if (event->guests[index].status == 2) {
            yes++;
        }
    }
    return yes;
}

int64_t dom_rate_bp(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * 10000) / denominator;
}

bool dom_confirmed_full(const Event *event) {
    return dom_yes_count(event) >= event->capacity;
}

const char *dom_status_name(int status) {
    if (status == 2) {
        return "yes";
    }
    if (status == 1) {
        return "wait";
    }
    return "no";
}
