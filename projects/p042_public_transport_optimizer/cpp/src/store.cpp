#include "app.hpp"

using namespace std;

bool store_has_stop(const Store &store, const string &stop_id) {
    return store.stops.find(stop_id) != store.stops.end();
}

bool store_has_route(const Store &store, const string &route_id) {
    return store.routes.find(route_id) != store.routes.end();
}

const Route *store_get_route(const Store &store, const string &route_id) {
    map<string, Route>::const_iterator it = store.routes.find(route_id);
    if (it == store.routes.end()) {
        return nullptr;
    }
    return &(it->second);
}

int store_stop_count(const Store &store) {
    return static_cast<int>(store.stops.size());
}

int store_route_count(const Store &store) {
    return static_cast<int>(store.routes.size());
}

bool store_add_stop(Store &store, const string &stop_id, int zone) {
    if (store_has_stop(store, stop_id)) {
        store.stops[stop_id].zone = zone;
        return true;
    }
    if (store_stop_count(store) >= MAX_STOPS) {
        return false;
    }
    Stop record;
    record.id = stop_id;
    record.zone = zone;
    store.stops[stop_id] = record;
    return true;
}

int store_remove_stop(Store &store, const string &stop_id) {
    map<string, Stop>::iterator it = store.stops.find(stop_id);
    if (it == store.stops.end()) {
        return -1;
    }
    int zone = it->second.zone;
    store.stops.erase(it);
    return zone;
}

bool store_add_route(Store &store, const Route &route) {
    if (!store_has_route(store, route.id) && store_route_count(store) >= MAX_ROUTES) {
        return false;
    }
    store.routes[route.id] = route;
    return true;
}

bool store_remove_route(Store &store, const string &route_id) {
    map<string, Route>::iterator it = store.routes.find(route_id);
    if (it == store.routes.end()) {
        return false;
    }
    store.routes.erase(it);
    return true;
}

vector<string> store_stop_ids(const Store &store) {
    vector<string> ids;
    for (map<string, Stop>::const_iterator it = store.stops.begin();
         it != store.stops.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<string> store_route_ids(const Store &store) {
    vector<string> ids;
    for (map<string, Route>::const_iterator it = store.routes.begin();
         it != store.routes.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

int store_out_degree(const Store &store, const string &stop_id) {
    int count = 0;
    for (map<string, Route>::const_iterator it = store.routes.begin();
         it != store.routes.end(); ++it) {
        if (it->second.from == stop_id) {
            count += 1;
        }
    }
    return count;
}

int store_in_degree(const Store &store, const string &stop_id) {
    int count = 0;
    for (map<string, Route>::const_iterator it = store.routes.begin();
         it != store.routes.end(); ++it) {
        if (it->second.to == stop_id) {
            count += 1;
        }
    }
    return count;
}

int store_zone_count(const Store &store) {
    map<int, bool> seen;
    for (map<string, Stop>::const_iterator it = store.stops.begin();
         it != store.stops.end(); ++it) {
        seen[it->second.zone] = true;
    }
    return static_cast<int>(seen.size());
}
