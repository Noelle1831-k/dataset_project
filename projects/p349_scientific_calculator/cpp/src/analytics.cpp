#include "app.hpp"

#include <string>

using namespace std;

static long long mean_value(long long total, int count) {
    if (count == 0) {
        return 0;
    }
    return trunc_div(total, static_cast<long long>(count));
}

string cmd_stats(const Store &store) {
    int count = query_count(store);
    if (count == 0) {
        return "ERR EMPTY";
    }
    long long total = store.total();
    long long minimum = store.minimum();
    long long maximum = store.maximum();
    long long mean = mean_value(total, count);
    string result = "STATS count=" + to_string(count);
    result += " sum=" + to_string(total);
    result += " min=" + to_string(minimum);
    result += " max=" + to_string(maximum);
    result += " mean=" + to_string(mean);
    return result;
}
