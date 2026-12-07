#include "app.hpp"

static long long cost_per_1000(const Vehicle *vehicle) {
    long long denominator = vehicle->odometer;
    if (denominator < 1) {
        denominator = 1;
    }
    return (vehicle->total_cost * 1000) / denominator;
}

static bool rank_less(Vehicle *left, Vehicle *right) {
    if (left->total_cost != right->total_cost) {
        return left->total_cost > right->total_cost;
    }
    if (left->service_count != right->service_count) {
        return left->service_count > right->service_count;
    }
    return left->vid < right->vid;
}

std::vector<Vehicle *> ranked_vehicles(Store &store, long long top) {
    std::vector<Vehicle *> vehicles = store.all_vehicles();
    std::sort(vehicles.begin(), vehicles.end(), rank_less);
    if (static_cast<long long>(vehicles.size()) > top) {
        vehicles.resize(static_cast<std::size_t>(top));
    }
    return vehicles;
}

RankRow rank_row(long long rank, Vehicle *vehicle) {
    RankRow row;
    row.rank = rank;
    row.vid = vehicle->vid;
    row.metric = cost_per_1000(vehicle);
    row.total_cost = vehicle->total_cost;
    row.count = vehicle->service_count;
    return row;
}

std::vector<RankRow> ranked_rows(Store &store, long long top) {
    std::vector<Vehicle *> vehicles = ranked_vehicles(store, top);
    std::vector<RankRow> rows;
    long long index = 0;
    for (std::size_t i = 0; i < vehicles.size(); i += 1) {
        index += 1;
        rows.push_back(rank_row(index, vehicles[i]));
    }
    return rows;
}
