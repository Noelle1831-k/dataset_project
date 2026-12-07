#include "app.h"

const char *due_status(const Vehicle *vehicle) {
    long long remaining = vehicle->next_due - vehicle->odometer;
    if (remaining <= 0) {
        return "DUE";
    }
    if (remaining <= 500) {
        return "SOON";
    }
    return "OK";
}

const char *add_vehicle(Store *store, const Parsed *args, Vehicle **out) {
    if (store_find(store, args->vid) != NULL) {
        return "DUP";
    }
    Vehicle *vehicle = store_create(store, args->vid, args->a, args->b);
    if (vehicle == NULL) {
        return "RANGE";
    }
    record_add(store, vehicle);
    *out = vehicle;
    return NULL;
}

static bool grow_events(Vehicle *vehicle) {
    if (vehicle->event_count < vehicle->event_cap) {
        return true;
    }
    int next_cap = vehicle->event_cap == 0 ? 4 : vehicle->event_cap * 2;
    Event *grown = (Event *)realloc(vehicle->events,
                                    sizeof(Event) * (size_t)next_cap);
    if (grown == NULL) {
        return false;
    }
    vehicle->events = grown;
    vehicle->event_cap = next_cap;
    return true;
}

const char *service_vehicle(Store *store, const Parsed *args, Vehicle **out) {
    Vehicle *vehicle = store_find(store, args->vid);
    if (vehicle == NULL) {
        return "NOENT";
    }
    if (args->a < vehicle->odometer) {
        return "RANGE";
    }
    if (vehicle->total_cost + args->b > COST_CAP) {
        return "RANGE";
    }
    if (!grow_events(vehicle)) {
        return "RANGE";
    }
    record_service(store, vehicle);
    Event *event = &vehicle->events[vehicle->event_count];
    memset(event, 0, sizeof(Event));
    event->seq = store_next_seq(store);
    event->mileage = args->a;
    event->cost = args->b;
    snprintf(event->stype, sizeof(event->stype), "%s", args->stype);
    vehicle->event_count++;
    vehicle->odometer = args->a;
    vehicle->last_service = args->a;
    vehicle->next_due = args->a + vehicle->interval;
    vehicle->total_cost += args->b;
    vehicle->service_count++;
    *out = vehicle;
    return NULL;
}

const char *drive_vehicle(Store *store, const Parsed *args, Vehicle **out) {
    Vehicle *vehicle = store_find(store, args->vid);
    if (vehicle == NULL) {
        return "NOENT";
    }
    if (vehicle->odometer + args->a > MILE_CAP) {
        return "RANGE";
    }
    record_drive(store, vehicle);
    vehicle->odometer += args->a;
    *out = vehicle;
    return NULL;
}
