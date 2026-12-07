#include "app.hpp"

long long median_cost(const std::vector<Event> &events) {
    if (events.size() == 0) {
        return 0;
    }
    std::vector<long long> costs;
    for (std::size_t i = 0; i < events.size(); i += 1) {
        costs.push_back(events[i].cost);
    }
    std::sort(costs.begin(), costs.end());
    std::size_t middle = costs.size() / 2;
    if (costs.size() % 2 == 1) {
        return costs[middle];
    }
    return (costs[middle - 1] + costs[middle]) / 2;
}

HistorySummary history_summary(const Vehicle &vehicle) {
    HistorySummary summary;
    summary.count = static_cast<long long>(vehicle.events.size());
    summary.total = vehicle.total_cost;
    summary.average = 0;
    if (summary.count > 0) {
        summary.average = summary.total / summary.count;
    }
    summary.last_type = "NONE";
    if (summary.count > 0) {
        summary.last_type = vehicle.events[vehicle.events.size() - 1].stype;
    }
    summary.median = median_cost(vehicle.events);
    return summary;
}

std::string history_header(const Vehicle &vehicle) {
    HistorySummary summary = history_summary(vehicle);
    return "HIST " + vehicle.vid + " " + std::to_string(summary.count) + " " +
           std::to_string(summary.total) + " " +
           std::to_string(summary.average) + " " +
           std::to_string(summary.median) + " " + summary.last_type;
}

FleetSummary fleet_summary(Store &store) {
    FleetSummary summary;
    summary.events = 0;
    summary.cost = 0;
    summary.average = 0;
    std::vector<Vehicle *> vehicles = store.all_vehicles();
    for (std::size_t i = 0; i < vehicles.size(); i += 1) {
        summary.events += vehicles[i]->service_count;
        summary.cost += vehicles[i]->total_cost;
    }
    if (summary.events > 0) {
        summary.average = summary.cost / summary.events;
    }
    return summary;
}

std::string rank_header(std::size_t shown, Store &store) {
    FleetSummary summary = fleet_summary(store);
    return "RANK " + std::to_string(shown) + " " +
           std::to_string(summary.events) + " " + std::to_string(summary.cost) +
           " " + std::to_string(summary.average);
}
