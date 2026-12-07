#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
Report buildReport(const vector<Calculation> &records) {
    if (records.empty()) throw EngineError("EMPTY");
    vector<i64> values;
    values.reserve(records.size());
    i64 total = 0;
    for (const Calculation &calc : records) {
        values.push_back(calc.value);
        total += calc.value;
    }
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    i64 mean = truncDiv(total, count);
    i64 median = 0;
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        median = values[middle];
    } else {
        median = truncDiv(values[middle - 1] + values[middle], 2);
    }
    return Report{count, mean, median, values.front(), values.back(),
                  values.back() - values.front()};
}

string renderReport(const Report &report) {
    return "OK REPORT count=" + to_string(report.count) +
           " mean=" + to_string(report.mean) +
           " median=" + to_string(report.median) +
           " min=" + to_string(report.minimum) +
           " max=" + to_string(report.maximum) +
           " spread=" + to_string(report.spread);
}
}  // namespace engine
