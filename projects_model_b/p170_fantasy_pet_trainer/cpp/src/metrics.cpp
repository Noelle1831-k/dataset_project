#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 medianOf(const vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) return 0;
    size_t middle = (count - 1) / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle] + values[middle + 1]) / 2;
}

i64 percentile(const vector<i64>& values, int percent) {
    if (values.empty()) return 0;
    size_t index = ((values.size() - 1) * static_cast<size_t>(percent)) / 100;
    return values[index];
}

}  // namespace

string MetricsCalculator::report() const {
    vector<Pet> pets = registry_.allPets();
    int count = static_cast<int>(pets.size());
    i64 sum = registry_.totalSum();
    if (count == 0) {
        return "REPORT count=0 sum=0 mean=0 median=0 p90=0 outliers=0 leader=-";
    }
    i64 mean = sum / count;
    vector<i64> values;
    values.reserve(pets.size());
    for (const Pet& pet : pets) values.push_back(pet.total());
    sort(values.begin(), values.end());
    int outliers = 0;
    for (i64 value : values) {
        if (value > mean * 2) ++outliers;
    }
    vector<Pet> order = ranked(pets);
    return "REPORT count=" + to_string(count) + " sum=" + to_string(sum) +
           " mean=" + to_string(mean) + " median=" + to_string(medianOf(values)) +
           " p90=" + to_string(percentile(values, 90)) +
           " outliers=" + to_string(outliers) + " leader=" + order.front().id;
}
