#include "app.hpp"

static Action snapshot(const std::string &kind, const Vehicle &vehicle) {
    Action action;
    action.kind = kind;
    action.vid = vehicle.vid;
    action.odometer = vehicle.odometer;
    action.last_service = vehicle.last_service;
    action.next_due = vehicle.next_due;
    action.total_cost = vehicle.total_cost;
    action.event_count = vehicle.service_count;
    return action;
}

void record_add(Store &store, const Vehicle &vehicle) {
    Action action;
    action.kind = "ADD";
    action.vid = vehicle.vid;
    action.odometer = 0;
    action.last_service = 0;
    action.next_due = 0;
    action.total_cost = 0;
    action.event_count = 0;
    store.actions.push_back(action);
}

void record_service(Store &store, const Vehicle &vehicle) {
    store.actions.push_back(snapshot("SERVICE", vehicle));
}

void record_drive(Store &store, const Vehicle &vehicle) {
    store.actions.push_back(snapshot("DRIVE", vehicle));
}

std::string undo(Store &store) {
    if (store.actions.size() == 0) {
        return "";
    }
    Action action = store.actions.back();
    store.actions.pop_back();
    if (action.kind == "ADD") {
        store.remove(action.vid);
        return action.kind;
    }
    Vehicle *vehicle = store.find(action.vid);
    if (vehicle == NULL) {
        return "";
    }
    vehicle->odometer = action.odometer;
    vehicle->last_service = action.last_service;
    vehicle->next_due = action.next_due;
    vehicle->total_cost = action.total_cost;
    vehicle->service_count = action.event_count;
    if (action.kind == "SERVICE" && vehicle->events.size() > 0) {
        vehicle->events.pop_back();
    }
    return action.kind;
}
