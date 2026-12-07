#include "app.h"

static bool ensure_actions(Store *store) {
    if (store->action_count < store->action_cap) {
        return true;
    }
    int next_cap = store->action_cap == 0 ? 8 : store->action_cap * 2;
    Action *grown = (Action *)realloc(store->actions,
                                      sizeof(Action) * (size_t)next_cap);
    if (grown == NULL) {
        return false;
    }
    store->actions = grown;
    store->action_cap = next_cap;
    return true;
}

static Action snapshot(const char *kind, const Vehicle *vehicle) {
    Action action;
    memset(&action, 0, sizeof(action));
    snprintf(action.kind, sizeof(action.kind), "%s", kind);
    snprintf(action.vid, sizeof(action.vid), "%s", vehicle->vid);
    action.odometer = vehicle->odometer;
    action.last_service = vehicle->last_service;
    action.next_due = vehicle->next_due;
    action.total_cost = vehicle->total_cost;
    action.event_count = vehicle->service_count;
    return action;
}

void record_add(Store *store, const Vehicle *vehicle) {
    if (!ensure_actions(store)) {
        return;
    }
    Action action;
    memset(&action, 0, sizeof(action));
    snprintf(action.kind, sizeof(action.kind), "ADD");
    snprintf(action.vid, sizeof(action.vid), "%s", vehicle->vid);
    store->actions[store->action_count] = action;
    store->action_count++;
}

void record_service(Store *store, const Vehicle *vehicle) {
    if (!ensure_actions(store)) {
        return;
    }
    store->actions[store->action_count] = snapshot("SERVICE", vehicle);
    store->action_count++;
}

void record_drive(Store *store, const Vehicle *vehicle) {
    if (!ensure_actions(store)) {
        return;
    }
    store->actions[store->action_count] = snapshot("DRIVE", vehicle);
    store->action_count++;
}

const char *undo(Store *store) {
    if (store->action_count == 0) {
        return NULL;
    }
    store->action_count--;
    Action action = store->actions[store->action_count];
    if (strcmp(action.kind, "ADD") == 0) {
        store_remove(store, action.vid);
        return "ADD";
    }
    Vehicle *vehicle = store_find(store, action.vid);
    if (vehicle == NULL) {
        return NULL;
    }
    vehicle->odometer = action.odometer;
    vehicle->last_service = action.last_service;
    vehicle->next_due = action.next_due;
    vehicle->total_cost = action.total_cost;
    vehicle->service_count = action.event_count;
    if (strcmp(action.kind, "SERVICE") == 0 && vehicle->event_count > 0) {
        vehicle->event_count--;
    }
    if (strcmp(action.kind, "SERVICE") == 0) {
        return "SERVICE";
    }
    return "DRIVE";
}
