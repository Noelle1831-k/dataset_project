#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::BadId: return "BAD_ID";
        case Status::BadField: return "BAD_FIELD";
        case Status::BadMode: return "BAD_MODE";
        case Status::DupId: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoRoute: return "NO_ROUTE";
        case Status::RollbackRange: return "ROLLBACK_RANGE";
        case Status::EmptyJournal: return "EMPTY_JOURNAL";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
        default: return "OK";
    }
}

const vector<string>& engine::road_fields() {
    static const vector<string> fields{"distance", "traffic", "quality"};
    return fields;
}

const vector<string>& engine::route_modes() {
    static const vector<string> modes{"distance", "time", "quality"};
    return modes;
}

const vector<string>& engine::rank_modes() {
    static const vector<string> modes{"quality", "speed", "efficiency"};
    return modes;
}

bool engine::field_bounds(const string& field, i64& low, i64& high) {
    if (field == "distance") {
        low = 1;
        high = 100000;
    } else if (field == "traffic" || field == "quality") {
        low = 0;
        high = 100;
    } else {
        return false;
    }
    return true;
}

bool engine::road_is_valid(const Road& road) {
    if (!(valid_name(road.id) && valid_name(road.from) && valid_name(road.to))) {
        return false;
    }
    for (const string& field : road_fields()) {
        i64 low = 0;
        i64 high = 0;
        field_bounds(field, low, high);
        const i64 value = field == "distance" ? road.distance
            : field == "traffic" ? road.traffic : road.quality;
        if (value < low || value > high) return false;
    }
    return true;
}

Road engine::create_road(const string& id, const string& from,
                         const string& to, i64 distance, i64 traffic,
                         i64 quality) {
    Road road;
    road.id = id;
    road.from = from;
    road.to = to;
    road.distance = distance;
    road.traffic = traffic;
    road.quality = quality;
    return road;
}

string engine::render_road(const Road& road) {
    return road.id + " " + road.from + " " + road.to + " "
        + to_string(road.distance) + " " + to_string(road.traffic)
        + " " + to_string(road.quality);
}
