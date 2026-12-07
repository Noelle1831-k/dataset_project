#include "common.hpp"
using namespace std;
namespace engine {
static i64 median_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

string report(const Registry& registry) {
    vector<Item> items = registry.all();
    if (items.empty()) {
        return "REPORT count=0 avg=0 median=0 cultures=0";
    }
    i64 total = 0;
    vector<i64> scores;
    for (const Item& item : items) {
        total += item.score;
        scores.push_back(item.score);
    }
    i64 count = static_cast<i64>(items.size());
    ostringstream stream;
    stream << "REPORT count=" << count << " avg=" << total / count
           << " median=" << median_of(scores)
           << " cultures=" << registry.culture_count();
    return stream.str();
}

string inspect(const Registry& registry, const vector<string>& args) {
    if (args.size() != 1) {
        return "ERR BAD_ARG";
    }
    const Item* item = registry.get(args[0]);
    if (item == nullptr) {
        return "ERR NOT_FOUND";
    }
    return item->line();
}
}
