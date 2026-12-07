#include "app.hpp"

static bool due_less(const DueRow &left, const DueRow &right) {
    if (left.remaining != right.remaining) {
        return left.remaining < right.remaining;
    }
    return left.vid < right.vid;
}

std::vector<DueRow> due_list(Store &store, long long window) {
    std::vector<DueRow> rows;
    std::vector<Vehicle *> vehicles = store.all_vehicles();
    for (std::size_t i = 0; i < vehicles.size(); i += 1) {
        Vehicle *vehicle = vehicles[i];
        long long remaining = vehicle->next_due - vehicle->odometer;
        if (remaining <= window) {
            DueRow row;
            row.remaining = remaining;
            row.vid = vehicle->vid;
            row.next_due = vehicle->next_due;
            rows.push_back(row);
        }
    }
    std::sort(rows.begin(), rows.end(), due_less);
    return rows;
}

static bool history_greater(const Event &left, const Event &right) {
    if (left.mileage != right.mileage) {
        return left.mileage > right.mileage;
    }
    return left.seq > right.seq;
}

std::vector<Event> history_rows(const Vehicle &vehicle) {
    std::vector<Event> rows = vehicle.events;
    std::sort(rows.begin(), rows.end(), history_greater);
    return rows;
}
