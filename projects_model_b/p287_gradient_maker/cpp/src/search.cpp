#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> &filterKeys() {
    static const vector<string> keys = {
        "type", "min_stops", "max_stops", "min_angle",
        "max_angle", "sort", "limit", "mode"};
    return keys;
}

Status parseQuery(const Fields &fields, Query &query) {
    query.type.clear();
    query.minStops = 0;
    query.maxStops = 16;
    query.minAngle = 0;
    query.maxAngle = 359;
    query.sort = "id";
    query.limit = 0;
    query.mode = "list";
    if (hasKey(fields, "type")) {
        Status status = parseType(fields, query.type);
        if (status != Status::Ok) {
            return status;
        }
    }
    for (const char *key : {"min_stops", "max_stops"}) {
        if (hasKey(fields, key)) {
            i64 value = 0;
            Status status = parseIntField(fields, key, 0, 16, value);
            if (status != Status::Ok) {
                return status;
            }
            if (string(key) == "min_stops") {
                query.minStops = value;
            } else {
                query.maxStops = value;
            }
        }
    }
    for (const char *key : {"min_angle", "max_angle"}) {
        if (hasKey(fields, key)) {
            i64 value = 0;
            Status status = parseIntField(fields, key, 0, 359, value);
            if (status != Status::Ok) {
                return status;
            }
            if (string(key) == "min_angle") {
                query.minAngle = value;
            } else {
                query.maxAngle = value;
            }
        }
    }
    if (query.minStops > query.maxStops || query.minAngle > query.maxAngle) {
        return Status::BadRange;
    }
    if (hasKey(fields, "sort")) {
        string raw = fields.at("sort");
        for (size_t index = 0; index < raw.size(); ++index) {
            raw[index] = static_cast<char>(tolower(static_cast<unsigned char>(raw[index])));
        }
        if (raw != "id" && raw != "stops" && raw != "angle") {
            return Status::BadArg;
        }
        query.sort = raw;
    }
    if (hasKey(fields, "limit")) {
        i64 value = 0;
        Status status = parseIntField(fields, "limit", 1, 100, value);
        if (status != Status::Ok) {
            return status;
        }
        query.limit = value;
    }
    if (hasKey(fields, "mode")) {
        string raw = fields.at("mode");
        for (size_t index = 0; index < raw.size(); ++index) {
            raw[index] = static_cast<char>(tolower(static_cast<unsigned char>(raw[index])));
        }
        if (raw != "list" && raw != "stats") {
            return Status::BadArg;
        }
        query.mode = raw;
    }
    return Status::Ok;
}

bool matches(const Gradient &gradient, const Query &query) {
    if (!query.type.empty() && gradient.type != query.type) {
        return false;
    }
    i64 count = static_cast<i64>(gradient.stops.size());
    if (count < query.minStops || count > query.maxStops) {
        return false;
    }
    if (gradient.angle < query.minAngle || gradient.angle > query.maxAngle) {
        return false;
    }
    return true;
}

vector<Gradient> applyFilter(const Registry &registry, const Query &query) {
    vector<Gradient> rows;
    for (const Gradient &gradient : registry.all()) {
        if (matches(gradient, query)) {
            rows.push_back(gradient);
        }
    }
    if (query.sort == "stops") {
        sort(rows.begin(), rows.end(), [](const Gradient &left, const Gradient &right) {
            if (left.stops.size() != right.stops.size()) {
                return left.stops.size() > right.stops.size();
            }
            return left.id < right.id;
        });
    } else if (query.sort == "angle") {
        sort(rows.begin(), rows.end(), [](const Gradient &left, const Gradient &right) {
            if (left.angle != right.angle) {
                return left.angle < right.angle;
            }
            return left.id < right.id;
        });
    } else {
        sort(rows.begin(), rows.end(), [](const Gradient &left, const Gradient &right) {
            return left.id < right.id;
        });
    }
    if (query.limit > 0 && static_cast<i64>(rows.size()) > query.limit) {
        rows.resize(static_cast<size_t>(query.limit));
    }
    return rows;
}

}  // namespace engine
