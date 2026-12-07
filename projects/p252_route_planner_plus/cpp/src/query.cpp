#include "app.hpp"

using namespace std;

bool routeMatches(const Route &route, const string &mode, long long maxScore)
{
    if (mode != "*" && route.mode != mode) {
        return false;
    }
    return computeScore(route) <= maxScore;
}

vector<Route> selectRoutes(RouteStore &store, const string &mode,
                           long long maxScore)
{
    vector<Route> chosen;
    for (const string &id : store.ids()) {
        Route *route = store.get(id);
        if (routeMatches(*route, mode, maxScore)) {
            chosen.push_back(*route);
        }
    }
    return chosen;
}

string formatRoute(const Route &route)
{
    vector<string> parts;
    parts.push_back("ROUTE");
    parts.push_back(route.id);
    parts.push_back(route.mode);
    parts.push_back(route.origin);
    parts.push_back(route.dest);
    parts.push_back(to_string(route.dist));
    parts.push_back(to_string(route.minutes));
    parts.push_back(to_string(route.cost));
    parts.push_back(to_string(route.traffic));
    parts.push_back(to_string(computeScore(route)));
    string line;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            line += " ";
        }
        line += parts[i];
    }
    return line;
}
