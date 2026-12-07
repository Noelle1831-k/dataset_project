#include "app.hpp"

using namespace std;

Route *RouteStore::get(const string &id)
{
    map<string, Route>::iterator it = routes.find(id);
    if (it == routes.end()) {
        return nullptr;
    }
    return &it->second;
}

bool RouteStore::has(const string &id) const
{
    return routes.find(id) != routes.end();
}

void RouteStore::put(const Route &route)
{
    routes[route.id] = route;
}

void RouteStore::remove(const string &id)
{
    routes.erase(id);
}

int RouteStore::count() const
{
    return static_cast<int>(routes.size());
}

vector<string> RouteStore::ids() const
{
    vector<string> result;
    for (const auto &entry : routes) {
        result.push_back(entry.first);
    }
    return result;
}

map<string, Route> RouteStore::snapshot() const
{
    map<string, Route> saved = routes;
    return saved;
}

void RouteStore::restore(const map<string, Route> &saved)
{
    routes = saved;
}
