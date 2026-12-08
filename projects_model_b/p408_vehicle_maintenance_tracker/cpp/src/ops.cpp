#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

string engine::OperationEngine::apply_register(const Parsed& parsed) {
    vector<string> values = require_keys(
        parsed, {"id", "make", "year", "mileage", "interval"});
    const string id = decode_text(values[0], 1, 16);
    const string make = decode_text(values[1], 1, 20);
    const int year = static_cast<int>(decode_int(values[2], YEAR_MIN, YEAR_MAX));
    const i64 mileage = decode_int(values[3], 0, MILEAGE_MAX);
    const i64 interval = decode_int(values[4], INTERVAL_MIN, INTERVAL_MAX);
    Vehicle vehicle = build_vehicle(id, make, year, mileage, interval);
    const i64 due = vehicle.due;
    const Status inserted = registry_insert(registry_, std::move(vehicle));
    if (inserted != Status::Ok) {
        throw EngineError(inserted);
    }
    const Status recorded = journal_record_register(journal_, id);
    if (recorded != Status::Ok) {
        throw EngineError(recorded);
    }
    return "OK REGISTER id=" + id + " year=" + to_string(year) +
           " due=" + to_string(due);
}

string engine::OperationEngine::apply_service(const Parsed& parsed) {
    vector<string> values = require_keys(parsed, {"id", "type", "km", "cost"});
    const string id = decode_text(values[0], 1, 16);
    const string kind = normalize_type(values[1]);
    const i64 km = decode_int(values[2], 0, MILEAGE_MAX);
    const i64 cost = decode_int(values[3], 0, COST_MAX);
    Vehicle* vehicle = registry_lookup(registry_, id);
    if (vehicle == nullptr) {
        throw EngineError(Status::NotFound);
    }
    if (vehicle->services >= MAX_RECORDS) {
        throw EngineError(Status::Capacity);
    }
    ServiceRecord record = build_record(*vehicle, vehicle->services + 1, kind, km, cost);
    Vehicle snapshot = *vehicle;
    const Status recorded = journal_record_service(journal_, snapshot);
    if (recorded != Status::Ok) {
        throw EngineError(recorded);
    }
    vehicle->records.push_back(record);
    vehicle->services += 1;
    vehicle->mileage = km;
    vehicle->cost += cost;
    vehicle->last_type = kind;
    vehicle->due += vehicle->interval;
    return "OK SERVICE id=" + id + " type=" + kind + " km=" + to_string(km) +
           " cost=" + to_string(cost) + " count=" + to_string(vehicle->services) +
           " due=" + to_string(vehicle->due);
}

DueState engine::OperationEngine::due_snapshot(const Vehicle& vehicle) const {
    const i64 remaining = vehicle.due - vehicle.mileage;
    return DueState{remaining, due_status(remaining, vehicle.interval)};
}

string engine::operation_register(OperationEngine& engine, const Parsed& parsed) {
    return engine.apply_register(parsed);
}

string engine::operation_service(OperationEngine& engine, const Parsed& parsed) {
    return engine.apply_service(parsed);
}

DueState engine::operation_due(const OperationEngine& engine, const Vehicle& vehicle) {
    return engine.due_snapshot(vehicle);
}
