#include "app.hpp"

using namespace std;

Stats statistics(RouteStore &store, const string &mode)
{
    vector<long long> values;
    long long total = 0;
    for (const string &id : store.ids()) {
        Route *route = store.get(id);
        if (mode == "*" || route->mode == mode) {
            long long score = computeScore(*route);
            values.push_back(score);
            total += score;
        }
    }
    long long count = static_cast<long long>(values.size());
    if (count == 0) {
        return Stats{0, 0, 0, 0, 0, 0};
    }
    sort(values.begin(), values.end());
    long long mean = total / count;
    long long median = values[(count - 1) / 2];
    return Stats{count, total, mean, median, values.front(), values.back()};
}

string statsLine(RouteStore &store, const string &mode)
{
    Stats result = statistics(store, mode);
    vector<long long> fields = {result.count, result.sum, result.mean,
                                result.median, result.minimum, result.maximum};
    string line = "STATS";
    for (long long value : fields) {
        line += " " + to_string(value);
    }
    return line;
}
