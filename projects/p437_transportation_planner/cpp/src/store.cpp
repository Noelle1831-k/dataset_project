#include "app.hpp"

Route::Route()
    : dist(0), dur(0), cost(0), seq(0) {
}

Route::Route(const std::string &id, const std::string &m, const std::string &s,
             const std::string &d, long long km, long long minutes, long long cents,
             int stamp)
    : rid(id), mode(m), src(s), dst(d), dist(km), dur(minutes), cost(cents), seq(stamp) {
}

Route Route::clone() const {
    return Route(rid, mode, src, dst, dist, dur, cost, seq);
}

void Route::apply_metrics(long long km, long long minutes, long long cents) {
    dist = km;
    dur = minutes;
    cost = cents;
}

long long Route::pace_score() const {
    if (dur <= 0) {
        return 0;
    }
    return (dist * 1000) / dur;
}

Record::Record()
    : has_route(false), prev_dist(0), prev_dur(0), prev_cost(0) {
}

Store::Store()
    : stamp(0), graph_rev(0), graph_valid(false) {
}

int Store::next_stamp() {
    stamp += 1;
    return stamp;
}

int Store::count() const {
    return static_cast<int>(routes.size());
}

bool Store::has(const std::string &rid) const {
    return routes.find(rid) != routes.end();
}

Route *Store::get(const std::string &rid) {
    std::map<std::string, Route>::iterator found = routes.find(rid);
    if (found == routes.end()) {
        return NULL;
    }
    return &found->second;
}

const Route *Store::get(const std::string &rid) const {
    std::map<std::string, Route>::const_iterator found = routes.find(rid);
    if (found == routes.end()) {
        return NULL;
    }
    return &found->second;
}

void Store::put(const Route &route) {
    routes[route.rid] = route;
    graph_rev += 1;
    graph_valid = false;
    graph.clear();
}

bool Store::drop(const std::string &rid) {
    std::map<std::string, Route>::iterator found = routes.find(rid);
    if (found == routes.end()) {
        return false;
    }
    routes.erase(found);
    graph_rev += 1;
    graph_valid = false;
    graph.clear();
    return true;
}

void Store::invalidate() {
    graph_rev += 1;
    graph_valid = false;
    graph.clear();
}
