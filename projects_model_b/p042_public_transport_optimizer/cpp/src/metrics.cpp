#include "common.hpp"
using namespace std;
using namespace engine;
static i64 medianValue(vector<int> values) {
    sort(values.begin(), values.end());
    size_t size = values.size();
    if (size % 2 == 1) return values[size / 2];
    return (static_cast<i64>(values[size / 2 - 1]) + values[size / 2]) / 2;
}
static int p90Value(vector<int> values) {
    sort(values.begin(), values.end());
    size_t index = static_cast<size_t>((9 * values.size() + 9) / 10 - 1);
    if (index >= values.size()) index = values.size() - 1;
    return values[index];
}
string engine::metricsReport(Registry &registry, Journal &journal) {
    vector<Route> routes = registry.all();
    if (routes.empty()) throw Error("ERR_EMPTY");
    vector<int> fares;
    vector<int> minutes;
    i64 total = 0;
    for (const Route &route : routes) {
        fares.push_back(route.fare);
        minutes.push_back(route.minutes);
        total += route.fare;
    }
    const Route *best = nullptr;
    for (const Route &route : routes) {
        if (best == nullptr || domScore(route) > domScore(*best)
            || (domScore(route) == domScore(*best) && route.id < best->id)) best = &route;
    }
    ostringstream out;
    out << "REPORT routes=" << routes.size()
        << " mean_fare=" << total / static_cast<i64>(routes.size())
        << " median_fare=" << medianValue(fares)
        << " p90_minutes=" << p90Value(minutes)
        << " best=" << best->id << " best_score=" << domScore(*best)
        << " ops=" << journal.depth();
    return out.str();
}
