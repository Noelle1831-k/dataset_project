#include "app.hpp"

std::string due_status(const Vehicle &vehicle) {
    long long remaining = vehicle.next_due - vehicle.odometer;
    if (remaining <= 0) {
        return "DUE";
    }
    if (remaining <= 500) {
        return "SOON";
    }
    return "OK";
}

std::string add_vehicle(Store &store, const Parsed &args, Vehicle *&out) {
    if (store.find(args.vid) != NULL) {
        return "DUP";
    }
    Vehicle *vehicle = store.create(args.vid, args.a, args.b);
    record_add(store, *vehicle);
    out = vehicle;
    return "";
}

std::string service_vehicle(Store &store, const Parsed &args, Vehicle *&out) {
    Vehicle *vehicle = store.find(args.vid);
    if (vehicle == NULL) {
        return "NOENT";
    }
    if (args.a < vehicle->odometer) {
        return "RANGE";
    }
    if (vehicle->total_cost + args.b > COST_CAP) {
        return "RANGE";
    }
    record_service(store, *vehicle);
    Event event;
    event.seq = store.next_event_seq();
    event.mileage = args.a;
    event.cost = args.b;
    event.stype = args.stype;
    vehicle->events.push_back(event);
    vehicle->odometer = args.a;
    vehicle->last_service = args.a;
    vehicle->next_due = args.a + vehicle->interval;
    vehicle->total_cost += args.b;
    vehicle->service_count += 1;
    out = vehicle;
    return "";
}

std::string drive_vehicle(Store &store, const Parsed &args, Vehicle *&out) {
    Vehicle *vehicle = store.find(args.vid);
    if (vehicle == NULL) {
        return "NOENT";
    }
    if (vehicle->odometer + args.a > MILE_CAP) {
        return "RANGE";
    }
    record_drive(store, *vehicle);
    vehicle->odometer += args.a;
    out = vehicle;
    return "";
}
