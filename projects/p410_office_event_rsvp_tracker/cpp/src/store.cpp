#include "app.hpp"

void copy_text(char *dst, size_t size, const std::string &src) {
    if (size == 0) {
        return;
    }
    size_t limit = size - 1;
    size_t i = 0;
    while (i < limit && i < src.size()) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

void state_init(State *state) {
    state->event_count = 0;
    state->action_count = 0;
    for (int i = 0; i < MAX_EVENTS; i += 1) {
        state->events[i].guest_count = 0;
    }
}

Event *find_event(State *state, const char *eid) {
    for (int i = 0; i < state->event_count; i += 1) {
        if (std::strcmp(state->events[i].id, eid) == 0) {
            return &state->events[i];
        }
    }
    return nullptr;
}

Guest *find_guest(Event *event, const char *gid) {
    if (event == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < event->guest_count; i += 1) {
        if (std::strcmp(event->guests[i].id, gid) == 0) {
            return &event->guests[i];
        }
    }
    return nullptr;
}

bool add_event(State *state, const Event *event) {
    if (state->event_count >= MAX_EVENTS) {
        return false;
    }
    state->events[state->event_count] = *event;
    state->event_count += 1;
    return true;
}

bool remove_event(State *state, const char *eid) {
    for (int i = 0; i < state->event_count; i += 1) {
        if (std::strcmp(state->events[i].id, eid) == 0) {
            for (int j = i; j + 1 < state->event_count; j += 1) {
                state->events[j] = state->events[j + 1];
            }
            state->event_count -= 1;
            return true;
        }
    }
    return false;
}

bool add_guest(Event *event, const Guest *guest) {
    if (event->guest_count >= MAX_GUESTS) {
        return false;
    }
    event->guests[event->guest_count] = *guest;
    event->guest_count += 1;
    return true;
}

bool remove_guest(Event *event, const char *gid) {
    for (int i = 0; i < event->guest_count; i += 1) {
        if (std::strcmp(event->guests[i].id, gid) == 0) {
            for (int j = i; j + 1 < event->guest_count; j += 1) {
                event->guests[j] = event->guests[j + 1];
            }
            event->guest_count -= 1;
            return true;
        }
    }
    return false;
}
