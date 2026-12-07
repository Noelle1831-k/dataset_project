#include "app.hpp"

using namespace std;

long long computeScore(const Route &route)
{
    long long minutes = route.minutes;
    long long traffic = route.traffic;
    long long effective = minutes + (minutes * traffic) / 200;
    long long score = effective * 100;
    score += route.dist / 20;
    score += route.cost / 2;
    score += modeCode(route.mode);
    return score;
}

static bool routeLess(const Route &left, const Route &right)
{
    long long a = computeScore(left);
    long long b = computeScore(right);
    if (a != b) {
        return a < b;
    }
    return left.id < right.id;
}

vector<Route> sortedForRank(const vector<Route> &routes)
{
    vector<Route> ordered = routes;
    int index = 1;
    while (index < static_cast<int>(ordered.size())) {
        Route current = ordered[index];
        int cursor = index - 1;
        while (cursor >= 0 && routeLess(current, ordered[cursor])) {
            ordered[cursor + 1] = ordered[cursor];
            cursor -= 1;
        }
        ordered[cursor + 1] = current;
        index += 1;
    }
    return ordered;
}

vector<Route> topRoutes(RouteStore &store, const string &mode, int limit)
{
    vector<Route> candidates;
    for (const string &id : store.ids()) {
        Route *route = store.get(id);
        if (mode == "*" || route->mode == mode) {
            candidates.push_back(*route);
        }
    }
    vector<Route> ordered = sortedForRank(candidates);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(limit);
    }
    return ordered;
}
