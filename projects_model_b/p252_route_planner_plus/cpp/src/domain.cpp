#include "common.hpp"

using namespace std;
using namespace engine;

string engine::parse_mode(const string &raw) {
    string value = raw;
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (value != "WALK" && value != "BUS" && value != "CAR") {
        throw CliError("BAD_ARGS");
    }
    return value;
}

Route engine::build_route(const string &rid, const string &mode, i64 distance,
                          i64 traffic, i64 cost) {
    if (distance < 1 || distance > DISTANCE_MAX || traffic < 0 ||
        traffic > 100 || cost < 0 || cost > COST_MAX) {
        throw CliError("BAD_ARGS");
    }
    Route route;
    route.rid = rid;
    route.mode = parse_mode(mode);
    route.distance = distance;
    route.traffic = traffic;
    route.cost = cost;
    return route;
}

i64 engine::travel_minutes(const Route &route) {
    i64 speed = 80;
    if (route.mode == "BUS") {
        speed = 500;
    } else if (route.mode == "CAR") {
        speed = 750;
    }
    i64 congestion = 10000 + route.traffic * 50;
    return (route.distance * congestion) / (speed * 10000);
}

i64 engine::route_score(const Route &route) {
    return travel_minutes(route) * 1000 + route.cost / 50;
}

string engine::render_route(const Route &route, i64 rank, const string &head) {
    string line = head;
    if (rank >= 0) {
        line += " rank=" + to_string(rank);
    }
    line += " id=" + route.rid + " mode=" + route.mode +
            " distance=" + to_string(route.distance) +
            " traffic=" + to_string(route.traffic) +
            " cost=" + to_string(route.cost) +
            " minutes=" + to_string(travel_minutes(route)) +
            " score=" + to_string(route_score(route));
    return line;
}
