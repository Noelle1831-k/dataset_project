#include "common.hpp"
using namespace std;
using namespace engine;

string engine::render_route(const Route& route) {
    return "ROUTE id=" + route.id + " from=" + route.origin + " to=" + route.destination +
        " km=" + to_string(route.distance) + " min=" + to_string(route.duration) +
        " cost=" + to_string(route.cost) + " mode=" + route.mode +
        " xfers=" + to_string(route.transfers) + " score=" + to_string(route.score());
}

string engine::render_plan(i64 rank, const Route& route) {
    return "PLAN " + to_string(rank) + " id=" + route.id +
        " score=" + to_string(route.score()) + " min=" + to_string(route.duration) +
        " cost=" + to_string(route.cost) + " mode=" + route.mode;
}

i64 engine::median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

string engine::build_report(const Registry& registry) {
    vector<Route> routes = registry.values();
    if (routes.empty()) {
        return "REPORT count=0 avg_cost=0 avg_min=0 median_min=0 max_km=0 best=NONE";
    }
    sort(routes.begin(), routes.end(), [](const Route& a, const Route& b) {
        if (a.score() != b.score()) return a.score() > b.score();
        return a.id < b.id;
    });
    vector<i64> durations;
    for (const Route& route : routes) durations.push_back(route.duration);
    return "REPORT count=" + to_string(routes.size()) +
        " avg_cost=" + to_string(registry.total_cost() / static_cast<i64>(routes.size())) +
        " avg_min=" + to_string(registry.total_duration() / static_cast<i64>(routes.size())) +
        " median_min=" + to_string(median(durations)) +
        " max_km=" + to_string(registry.max_distance()) + " best=" + routes[0].id;
}
