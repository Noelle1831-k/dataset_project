#include "app.hpp"

Store::Store() : vehicles(), actions(), next_seq(1) {
}

Vehicle *Store::find(const std::string &vid) {
    std::map<std::string, Vehicle>::iterator it = vehicles.find(vid);
    if (it == vehicles.end()) {
        return NULL;
    }
    return &it->second;
}

Vehicle *Store::create(const std::string &vid, long long interval,
                       long long odo) {
    Vehicle vehicle;
    vehicle.vid = vid;
    vehicle.interval = interval;
    vehicle.odometer = odo;
    vehicle.last_service = 0;
    vehicle.next_due = interval;
    vehicle.total_cost = 0;
    vehicle.service_count = 0;
    vehicles[vid] = vehicle;
    return &vehicles[vid];
}

bool Store::remove(const std::string &vid) {
    return vehicles.erase(vid) > 0;
}

std::vector<Vehicle *> Store::all_vehicles() {
    std::vector<Vehicle *> rows;
    std::map<std::string, Vehicle>::iterator it = vehicles.begin();
    while (it != vehicles.end()) {
        rows.push_back(&it->second);
        it++;
    }
    return rows;
}

long long Store::next_event_seq() {
    long long value = next_seq;
    next_seq += 1;
    return value;
}

std::size_t Store::vehicle_count() {
    return vehicles.size();
}
