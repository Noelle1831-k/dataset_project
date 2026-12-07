#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> REGISTER_KEYS = {"id", "mode", "distance_m", "base_min",
                                      "traffic_bps", "wait_min"};
const vector<string> UPDATE_KEYS = REGISTER_KEYS;
const vector<string> FILTER_KEYS = {"mode", "status", "min_distance_m",
                                    "max_distance_m", "sort", "order", "limit"};

const string *fieldOf(const vector<Field> &fields, const string &key) {
    for (const Field &field : fields) {
        if (field.key == key) {
            return &field.value;
        }
    }
    return nullptr;
}

bool lookupTrip(Registry &registry, const vector<Field> &fields, Trip *&trip,
                string &error) {
    const string *rawId = fieldOf(fields, "id");
    string tid;
    if (rawId == nullptr || !lex::parseIdentifier(*rawId, tid, error)) {
        if (rawId == nullptr) {
            error = "ERR ARG key=id";
        }
        return false;
    }
    trip = registry.find(tid);
    if (trip == nullptr) {
        error = "ERR NOT_FOUND id=" + tid;
        return false;
    }
    return true;
}

} // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Result OperationEngine::registerTrip(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, REGISTER_KEYS);
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, REGISTER_KEYS);
    if (!error.empty()) {
        return failure(error);
    }
    string tid;
    string mode;
    i64 distance = 0;
    i64 base = 0;
    i64 traffic = 0;
    i64 wait = 0;
    if (!lex::parseIdentifier(*fieldOf(fields, "id"), tid, error)
            || !lex::parseEnum(*fieldOf(fields, "mode"), dom::modeNames(), "mode", mode, error)
            || !lex::parseInteger(*fieldOf(fields, "distance_m"), "distance_m", 0,
                                  MAX_DISTANCE, distance, error)
            || !lex::parseInteger(*fieldOf(fields, "base_min"), "base_min", 0,
                                  MAX_MINUTES, base, error)
            || !lex::parseInteger(*fieldOf(fields, "traffic_bps"), "traffic_bps", 0,
                                  MAX_TRAFFIC, traffic, error)
            || !lex::parseInteger(*fieldOf(fields, "wait_min"), "wait_min", 0,
                                  MAX_MINUTES, wait, error)) {
        return failure(error);
    }
    if (registry_.find(tid) != nullptr) {
        return failure("ERR CONFLICT id=" + tid + " reason=exists");
    }
    journal_.recordAbsent(tid);
    Trip trip = dom::createTrip(tid, mode, distance, base, traffic, wait);
    registry_.put(trip);
    return success({"OK REGISTER id=" + tid + " status=planned estimate_min="
                    + to_string(trip.estimate_min)});
}

Result OperationEngine::updateTrip(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, UPDATE_KEYS);
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    Trip *trip = nullptr;
    if (!lookupTrip(registry_, fields, trip, error)) {
        return failure(error);
    }
    if (trip->status == 2) {
        return failure("ERR CONFLICT id=" + trip->tid + " reason=completed");
    }
    if (fields.size() == 1) {
        return failure("ERR ARG key=field");
    }
    bool modeSet = false;
    string newMode;
    if (fieldOf(fields, "mode") != nullptr) {
        if (!lex::parseEnum(*fieldOf(fields, "mode"), dom::modeNames(), "mode",
                            newMode, error)) {
            return failure(error);
        }
        modeSet = true;
    }
    i64 distance = trip->distance_m;
    i64 base = trip->base_min;
    i64 traffic = trip->traffic_bps;
    i64 wait = trip->wait_min;
    if (fieldOf(fields, "distance_m") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "distance_m"), "distance_m", 0,
                                  MAX_DISTANCE, distance, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "base_min") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "base_min"), "base_min", 0,
                                  MAX_MINUTES, base, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "traffic_bps") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "traffic_bps"), "traffic_bps", 0,
                                  MAX_TRAFFIC, traffic, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "wait_min") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "wait_min"), "wait_min", 0,
                                  MAX_MINUTES, wait, error)) {
        return failure(error);
    }
    journal_.recordBefore(*trip);
    if (modeSet) {
        trip->mode = newMode;
    }
    trip->distance_m = distance;
    trip->base_min = base;
    trip->traffic_bps = traffic;
    trip->wait_min = wait;
    dom::refreshEstimate(*trip);
    return success({"OK UPDATE id=" + trip->tid + " estimate_min="
                    + to_string(trip->estimate_min)});
}

Result OperationEngine::startTrip(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    Trip *trip = nullptr;
    if (!lookupTrip(registry_, fields, trip, error)) {
        return failure(error);
    }
    if (trip->status != 0) {
        return failure("ERR CONFLICT id=" + trip->tid + " reason=state");
    }
    journal_.recordBefore(*trip);
    trip->status = 1;
    return success({"OK START id=" + trip->tid + " status=active estimate_min="
                    + to_string(trip->estimate_min)});
}

Result OperationEngine::completeTrip(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, {"id", "actual_min"});
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, {"id", "actual_min"});
    if (!error.empty()) {
        return failure(error);
    }
    Trip *trip = nullptr;
    if (!lookupTrip(registry_, fields, trip, error)) {
        return failure(error);
    }
    if (trip->status != 1) {
        return failure("ERR CONFLICT id=" + trip->tid + " reason=not_active");
    }
    i64 actual = 0;
    if (!lex::parseInteger(*fieldOf(fields, "actual_min"), "actual_min", 0,
                           MAX_ACTUAL, actual, error)) {
        return failure(error);
    }
    journal_.recordBefore(*trip);
    trip->actual_min = actual;
    trip->status = 2;
    i64 delta = actual - trip->estimate_min;
    vector<string> lines = {"OK COMPLETE id=" + trip->tid + " status=done actual_min="
                            + to_string(actual) + " delta_min=" + to_string(delta)};
    if (dom::isLate(*trip)) {
        lines.push_back("ALERT id=" + trip->tid + " late_min="
                        + to_string(dom::lateMinutes(*trip)));
    }
    return success(lines);
}

Result OperationEngine::removeTrip(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    Trip *trip = nullptr;
    if (!lookupTrip(registry_, fields, trip, error)) {
        return failure(error);
    }
    const string tid = trip->tid;
    journal_.recordBefore(*trip);
    registry_.erase(tid);
    return success({"OK REMOVE id=" + tid});
}

Result OperationEngine::filterTrips(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, FILTER_KEYS);
    if (!error.empty()) {
        return failure(error);
    }
    string mode;
    string status;
    i64 low = 0;
    i64 high = MAX_DISTANCE;
    string sortKey = "id";
    string order = "asc";
    i64 limit = 0;
    if (fieldOf(fields, "mode") != nullptr
            && !lex::parseEnum(*fieldOf(fields, "mode"), dom::modeNames(), "mode", mode, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "status") != nullptr
            && !lex::parseEnum(*fieldOf(fields, "status"), dom::statusNames(), "status", status, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "min_distance_m") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "min_distance_m"), "min_distance_m",
                                  0, MAX_DISTANCE, low, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "max_distance_m") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "max_distance_m"), "max_distance_m",
                                  0, MAX_DISTANCE, high, error)) {
        return failure(error);
    }
    if (low > high) {
        return failure("ERR RANGE key=distance_range");
    }
    if (fieldOf(fields, "sort") != nullptr
            && !lex::parseEnum(*fieldOf(fields, "sort"),
                               {"id", "distance", "estimate", "actual"}, "sort", sortKey, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "order") != nullptr
            && !lex::parseEnum(*fieldOf(fields, "order"), {"asc", "desc"}, "order", order, error)) {
        return failure(error);
    }
    if (fieldOf(fields, "limit") != nullptr
            && !lex::parseInteger(*fieldOf(fields, "limit"), "limit", 1, 100, limit, error)) {
        return failure(error);
    }
    vector<Trip> rows = srch::selectTrips(registry_.allTrips(), mode, status, low,
                                          high, sortKey, order, limit);
    vector<string> lines = {"FILTER count=" + to_string(rows.size())};
    for (const Trip &trip : rows) {
        lines.push_back(met::formatTrip(trip));
    }
    return success(lines);
}

Result OperationEngine::reportTrips(const vector<Field> &fields) {
    if (!fields.empty()) {
        return failure("ERR ARG key=" + fields.front().key);
    }
    return success({met::reportLine(registry_)});
}

Result OperationEngine::rollbackTrips(const vector<Field> &fields) {
    string error = lex::checkAllowed(fields, {"steps"});
    if (!error.empty()) {
        return failure(error);
    }
    error = lex::requireFields(fields, {"steps"});
    if (!error.empty()) {
        return failure(error);
    }
    i64 steps = 0;
    if (!lex::parseInteger(*fieldOf(fields, "steps"), "steps", 1, 1000, steps, error)) {
        return failure(error);
    }
    if (journal_.depth() == 0) {
        return failure("ERR EMPTY what=journal");
    }
    i64 restored = journal_.rollback(registry_, steps);
    return success({"OK ROLLBACK steps=" + to_string(steps) + " restored="
                    + to_string(restored)});
}
