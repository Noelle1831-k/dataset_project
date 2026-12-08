#include "common.hpp"

using namespace std;
using namespace engine;

vector<const Vehicle*> engine::sorted_by_due(
    const vector<const Vehicle*>& vehicles, const OperationEngine& engine) {
    vector<const Vehicle*> ordered = vehicles;
    sort(ordered.begin(), ordered.end(),
         [&engine](const Vehicle* left, const Vehicle* right) {
             const DueState a = engine.due_snapshot(*left);
             const DueState b = engine.due_snapshot(*right);
             if (a.remaining != b.remaining) {
                 return a.remaining < b.remaining;
             }
             return left->id < right->id;
         });
    return ordered;
}

vector<const ServiceRecord*> engine::history_records(const Vehicle& vehicle) {
    vector<const ServiceRecord*> records;
    records.reserve(vehicle.records.size());
    for (const ServiceRecord& record : vehicle.records) {
        records.push_back(&record);
    }
    sort(records.begin(), records.end(),
         [](const ServiceRecord* left, const ServiceRecord* right) {
             return left->seq > right->seq;
         });
    return records;
}

bool engine::in_year_range(const Vehicle& vehicle, int year_min, int year_max) {
    return vehicle.year >= year_min && vehicle.year <= year_max;
}

vector<const ServiceRecord*> engine::matching_records(
    const Vehicle& vehicle, const string& kind) {
    vector<const ServiceRecord*> records;
    for (const ServiceRecord& record : vehicle.records) {
        if (kind.empty() || record.kind == kind) {
            records.push_back(&record);
        }
    }
    return records;
}

vector<const Vehicle*> engine::select_report_vehicles(
    const vector<const Vehicle*>& vehicles, int year_min, int year_max,
    const string& kind) {
    vector<const Vehicle*> selected;
    for (const Vehicle* vehicle : vehicles) {
        if (!in_year_range(*vehicle, year_min, year_max)) {
            continue;
        }
        if (!kind.empty() && matching_records(*vehicle, kind).empty()) {
            continue;
        }
        selected.push_back(vehicle);
    }
    return selected;
}

vector<RankRow> engine::rank_leaderboard(
    const vector<const Vehicle*>& vehicles, const string& kind, int limit) {
    vector<RankRow> rows;
    for (const Vehicle* vehicle : vehicles) {
        const vector<const ServiceRecord*> records = matching_records(*vehicle, kind);
        RankRow row;
        row.id = vehicle->id;
        row.services = kind.empty() ? vehicle->services
                                    : static_cast<int>(records.size());
        if (kind.empty()) {
            row.cost = vehicle->cost;
        } else {
            i64 total = 0;
            for (const ServiceRecord* record : records) {
                total += record->cost;
            }
            row.cost = total;
        }
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow& left, const RankRow& right) {
        if (left.services != right.services) {
            return left.services > right.services;
        }
        if (left.cost != right.cost) {
            return left.cost > right.cost;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<i64> engine::collect_costs(
    const vector<const Vehicle*>& vehicles, const string& kind) {
    vector<i64> costs;
    for (const Vehicle* vehicle : vehicles) {
        for (const ServiceRecord* record : matching_records(*vehicle, kind)) {
            costs.push_back(record->cost);
        }
    }
    return costs;
}
