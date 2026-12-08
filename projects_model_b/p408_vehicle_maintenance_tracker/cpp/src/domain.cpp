#include "common.hpp"

using namespace std;
using namespace engine;

EngineError::EngineError(Status code) : runtime_error(status_code(code)), code_(code) {}

Status EngineError::code() const {
    return code_;
}

string engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Value: return "VALUE";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::Capacity: return "CAPACITY";
        default: return "OK";
    }
}

bool engine::is_service_type(const string& kind) {
    return kind == "oil" || kind == "tire" || kind == "brake" || kind == "inspection";
}

Vehicle engine::build_vehicle(const string& id, const string& make, int year,
                              i64 mileage, i64 interval) {
    if (year < YEAR_MIN || year > YEAR_MAX || mileage < 0 || mileage > MILEAGE_MAX ||
        interval < INTERVAL_MIN || interval > INTERVAL_MAX) {
        throw EngineError(Status::Range);
    }
    Vehicle vehicle;
    vehicle.id = id;
    vehicle.make = make;
    vehicle.year = year;
    vehicle.mileage = mileage;
    vehicle.interval = interval;
    vehicle.due = mileage + interval;
    return vehicle;
}

ServiceRecord engine::build_record(const Vehicle& vehicle, int seq,
                                   const string& kind, i64 km, i64 cost) {
    if (km < vehicle.mileage || km > MILEAGE_MAX || cost < 0 || cost > COST_MAX) {
        throw EngineError(Status::Range);
    }
    ServiceRecord record;
    record.seq = seq;
    record.kind = kind;
    record.km = km;
    record.cost = cost;
    return record;
}

string engine::normalize_type(const string& raw) {
    if (!is_service_type(raw)) {
        throw EngineError(Status::Value);
    }
    return raw;
}

string engine::due_status(i64 remaining, i64 interval) {
    if (remaining <= 0) {
        return "OVERDUE";
    }
    if (remaining <= interval / 4) {
        return "SOON";
    }
    return "OK";
}

