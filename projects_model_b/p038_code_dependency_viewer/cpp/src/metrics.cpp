#include "common.hpp"

using namespace std;

namespace engine {

i64 meanX100(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (int value : values) {
        total += static_cast<i64>(value);
    }
    return (total * 100) / static_cast<i64>(values.size());
}

i64 medianX100(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return static_cast<i64>(ordered[middle]) * 100;
    }
    return (static_cast<i64>(ordered[middle - 1]) +
            static_cast<i64>(ordered[middle])) * 50;
}

string formatX100(i64 value) {
    if (value < 0) {
        fail("RANGE", "metric<0");
    }
    i64 fraction = value % 100;
    ostringstream out;
    out << value / 100 << '.';
    if (fraction < 10) {
        out << '0';
    }
    out << fraction;
    return out.str();
}

string summaryLine(size_t total, size_t shown, const vector<int> &values) {
    return "OK FILTER total=" + to_string(total) + " shown=" +
           to_string(shown) + " mean=" + formatX100(meanX100(values)) +
           " median=" + formatX100(medianX100(values));
}
}  // namespace engine
