#include "common.hpp"

using namespace std;
using namespace engine;

PlanResult engine::select_routes(const vector<Route> &routes, i64 budget,
                                 const string &mode, i64 maxdistance,
                                 i64 maxtraffic, i64 limit) {
    PlanResult result;
    for (const Route &route : routes) {
        if (route.cost > budget || (!mode.empty() && route.mode != mode)) {
            continue;
        }
        if (route.distance > maxdistance || route.traffic > maxtraffic) {
            continue;
        }
        result.chosen.push_back(route);
    }
    sort(result.chosen.begin(), result.chosen.end(),
         [](const Route &left, const Route &right) {
             i64 left_score = route_score(left);
             i64 right_score = route_score(right);
             if (left_score != right_score) {
                 return left_score < right_score;
             }
             return left.rid < right.rid;
         });
    result.eligible_count = static_cast<i64>(result.chosen.size());
    if (limit >= 0 && result.chosen.size() > static_cast<size_t>(limit)) {
        result.chosen.resize(static_cast<size_t>(limit));
    }
    return result;
}

string engine::render_plan(i64 eligible_count, const vector<Route> &chosen,
                           i64 budget) {
    string text = "PLAN eligible=" + to_string(eligible_count) +
                  " shown=" + to_string(chosen.size()) +
                  " budget=" + to_string(budget);
    for (size_t index = 0; index < chosen.size(); ++index) {
        text += "\n" + render_route(chosen[index], static_cast<i64>(index + 1));
    }
    return text;
}
