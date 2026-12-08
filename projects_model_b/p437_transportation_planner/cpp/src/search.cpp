#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool lessRoute(const Route &left, const Route &right, const string &mode) {
    if (mode == "id") {
        return left.rid < right.rid;
    }
    i64 scoreLeft = domEfficiency(left);
    i64 scoreRight = domEfficiency(right);
    if (mode == "dist" && left.dist_m != right.dist_m) {
        return left.dist_m > right.dist_m;
    }
    if (mode == "dur" && left.dur_min != right.dur_min) {
        return left.dur_min < right.dur_min;
    }
    if (mode == "cost" && left.cost_cents != right.cost_cents) {
        return left.cost_cents < right.cost_cents;
    }
    if (scoreLeft != scoreRight) {
        return scoreLeft > scoreRight;
    }
    if (left.dist_m != right.dist_m) {
        return left.dist_m > right.dist_m;
    }
    if (mode != "dur" && mode != "cost" && left.dur_min != right.dur_min) {
        return left.dur_min < right.dur_min;
    }
    return left.rid < right.rid;
}

}  // namespace

bool engine::srchMatches(const Route &route, const ValueSet &values) {
    if (hasText(values, "mode") && route.mode != textValue(values, "mode")) {
        return false;
    }
    if (hasNum(values, "maxcost") && route.cost_cents > numValue(values, "maxcost")) {
        return false;
    }
    if (hasNum(values, "mindist") && route.dist_m < numValue(values, "mindist")) {
        return false;
    }
    if (hasNum(values, "minscore") && domEfficiency(route) < numValue(values, "minscore")) {
        return false;
    }
    return true;
}

bool engine::srchLess(const Route &left, const Route &right, const string &mode) {
    return lessRoute(left, right, mode);
}

void engine::srchFilter(const Registry &reg, const ValueSet &values,
                        vector<string> &lines) {
    string order = hasText(values, "sort") ? textValue(values, "sort") : string("score");
    vector<Route> selected;
    for (const Route &route : regOrdered(reg)) {
        if (srchMatches(route, values)) {
            selected.push_back(route);
        }
    }
    sort(selected.begin(), selected.end(), [&order](const Route &left, const Route &right) {
        return lessRoute(left, right, order);
    });
    i64 limit = hasNum(values, "k") ? numValue(values, "k") : static_cast<i64>(selected.size());
    if (limit > static_cast<i64>(selected.size())) {
        limit = static_cast<i64>(selected.size());
    }
    vector<Route> kept(selected.begin(), selected.begin() + static_cast<ptrdiff_t>(limit));
    lines.push_back("FILTER count=" + to_string(static_cast<i64>(kept.size())));
    for (const Route &route : kept) {
        lines.push_back(metRouteLine(route));
    }
}

void engine::srchRank(const Registry &reg, const ValueSet &values, vector<string> &lines) {
    vector<Route> pool = regOrdered(reg);
    if (hasText(values, "mode")) {
        string mode = textValue(values, "mode");
        pool.erase(remove_if(pool.begin(), pool.end(), [&mode](const Route &route) {
            return route.mode != mode;
        }), pool.end());
    }
    sort(pool.begin(), pool.end(), [](const Route &left, const Route &right) {
        return lessRoute(left, right, "score");
    });
    i64 limit = hasNum(values, "k") ? numValue(values, "k") : 5;
    if (limit > static_cast<i64>(pool.size())) {
        limit = static_cast<i64>(pool.size());
    }
    vector<Route> kept(pool.begin(), pool.begin() + static_cast<ptrdiff_t>(limit));
    lines.push_back("RANK count=" + to_string(static_cast<i64>(kept.size())));
    for (size_t index = 0; index < kept.size(); index += 1) {
        const Route &route = kept[index];
        lines.push_back("RANKED rank=" + to_string(static_cast<i64>(index) + 1) + " id=" +
                        route.rid + " mode=" + route.mode +
                        " score=" + to_string(domEfficiency(route)));
    }
}
