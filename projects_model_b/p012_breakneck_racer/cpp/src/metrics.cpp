#include "common.hpp"

namespace engine {

using namespace std;

MetricsCalculator::MetricsCalculator(const Repository &repository) : repo_(repository) {}

vector<int> MetricsCalculator::points() const {
    vector<int> values;
    for (const Car &car : repo_.cars()) {
        values.push_back(car.points);
    }
    return values;
}

i64 MetricsCalculator::total() const {
    i64 sum = 0;
    for (int value : points()) {
        sum += value;
    }
    return sum;
}

i64 MetricsCalculator::mean() const {
    vector<int> values = points();
    if (values.empty()) {
        return 0;
    }
    return total() / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median() const {
    vector<int> values = points();
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (static_cast<i64>(values[middle - 1]) + values[middle]) / 2;
}

string MetricsCalculator::summary_line() const {
    vector<int> values = points();
    return "SUMMARY cars=" + to_string(values.size()) + " total=" + to_string(total())
        + " mean=" + to_string(mean()) + " median=" + to_string(median())
        + " races=" + to_string(repo_.total_races());
}

string format_summary(const Repository &repository) {
    MetricsCalculator calculator(repository);
    return calculator.summary_line();
}

string format_error(const string &code) {
    return "ERR " + (code.empty() ? "INTERNAL" : code);
}

} // namespace engine
