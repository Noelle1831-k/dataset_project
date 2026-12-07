#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> &engine::supported_modes() {
    static const vector<string> modes = {"WALK", "BUS", "METRO", "TAXI", "BIKE"};
    return modes;
}

bool engine::valid_mode(const string &mode) {
    const vector<string> &modes = supported_modes();
    for (const string &candidate : modes) {
        if (mode == candidate) {
            return true;
        }
    }
    return false;
}

bool engine::field_limits(const string &field, i64 &low, i64 &high) {
    if (field == "minutes") {
        low = 1;
        high = 1440;
        return true;
    }
    if (field == "km") {
        low = 1;
        high = 10000;
        return true;
    }
    if (field == "cost") {
        low = 0;
        high = 100000;
        return true;
    }
    if (field == "safety") {
        low = 0;
        high = 100;
        return true;
    }
    return false;
}

Route engine::build_route(const string &id, const string &src,
                          const string &dst, const string &mode,
                          i64 minutes, i64 km, i64 cost, i64 safety,
                          Status &status) {
    status = Status::Ok;
    if (src == dst) {
        status = Status::BadArg;
        return Route{};
    }
    if (!valid_mode(mode)) {
        status = Status::BadMode;
        return Route{};
    }
    const vector<pair<string, i64>> fields = {
        {"minutes", minutes}, {"km", km}, {"cost", cost}, {"safety", safety}
    };
    for (const pair<string, i64> &item : fields) {
        i64 low = 0;
        i64 high = 0;
        if (!field_limits(item.first, low, high) ||
            item.second < low || item.second > high) {
            status = Status::Bounds;
            return Route{};
        }
    }
    Route route;
    route.id = id;
    route.src = src;
    route.dst = dst;
    route.mode = mode;
    route.minutes = minutes;
    route.km = km;
    route.cost = cost;
    route.safety = safety;
    return route;
}

Route engine::replace_number(const Route &route, const string &field,
                             i64 value, Status &status) {
    status = Status::Ok;
    i64 low = 0;
    i64 high = 0;
    if (!field_limits(field, low, high)) {
        status = Status::Field;
        return Route{};
    }
    if (value < low || value > high) {
        status = Status::Bounds;
        return Route{};
    }
    Route next = route;
    if (field == "minutes") {
        next.minutes = value;
    } else if (field == "km") {
        next.km = value;
    } else if (field == "cost") {
        next.cost = value;
    } else {
        next.safety = value;
    }
    return next;
}

Route engine::replace_mode(const Route &route, const string &mode,
                           Status &status) {
    status = Status::Ok;
    if (!valid_mode(mode)) {
        status = Status::BadMode;
        return Route{};
    }
    Route next = route;
    next.mode = mode;
    return next;
}
