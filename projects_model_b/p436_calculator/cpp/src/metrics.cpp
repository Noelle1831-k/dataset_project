#include "common.hpp"

using namespace std;

namespace engine {

MetricsCalculator::MetricsCalculator(const Registry &registry) : registry_(registry) {}

std::vector<i64> MetricsCalculator::collect(const std::string &kind) const {
    std::vector<i64> values;
    for (const Record &record : registry_.active()) {
        if (kind == SCOPE_ALL || record.kind == kind) {
            values.push_back(record.value);
        }
    }
    std::sort(values.begin(), values.end());
    return values;
}

i64 MetricsCalculator::mean(const std::vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return dom_trunc_div(total, static_cast<i64>(values.size()));
}

i64 MetricsCalculator::median(const std::vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    return values[(values.size() - 1) / 2];
}

i64 MetricsCalculator::percentile(const std::vector<i64> &values, i64 pct) const {
    if (values.empty()) {
        return 0;
    }
    i64 rank = (pct * static_cast<i64>(values.size()) + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return values[static_cast<std::size_t>(rank - 1)];
}

i64 MetricsCalculator::deviation(const std::vector<i64> &values, i64 center) const {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += std::abs(value - center);
    }
    return dom_trunc_div(total, static_cast<i64>(values.size()));
}

i64 MetricsCalculator::outliers(const std::vector<i64> &values, i64 center, i64 spread) const {
    if (spread == 0) {
        return 0;
    }
    i64 count = 0;
    for (i64 value : values) {
        if (std::abs(value - center) >= 2 * spread) {
            count += 1;
        }
    }
    return count;
}

std::vector<std::string> MetricsCalculator::report(const std::string &kind) const {
    const std::vector<i64> values = collect(kind);
    i64 live = 0;
    i64 archived = 0;
    i64 issued = 0;
    registry_.totals(live, archived, issued);
    const i64 center = mean(values);
    const i64 spread = deviation(values, center);
    i64 sum = 0;
    for (i64 value : values) {
        sum += value;
    }
    std::string head = "REPORT " + kind + " count=" + std::to_string(static_cast<i64>(values.size())) +
                       " sum=" + std::to_string(sum) +
                       " min=" + std::to_string(values.empty() ? 0 : values.front()) +
                       " max=" + std::to_string(values.empty() ? 0 : values.back()) +
                       " mean=" + std::to_string(center) +
                       " median=" + std::to_string(median(values)) +
                       " p90=" + std::to_string(percentile(values, 90)) +
                       " mad=" + std::to_string(spread) +
                       " outliers=" + std::to_string(outliers(values, center, spread));
    std::string footer = "INVENTORY live=" + std::to_string(live) +
                         " archived=" + std::to_string(archived) +
                         " issued=" + std::to_string(issued) +
                         " total=" + std::to_string(srch_kind_total(registry_, kind));
    return {head, footer};
}

std::vector<std::string> met_render_inspect(const Record *record) {
    if (record == nullptr) {
        return out_err("NOT_FOUND");
    }
    return {"INSPECT " + std::to_string(record->rid) + " " + record->name + " " + record->kind +
            " " + std::to_string(record->value) + " " + record->status + " " +
            std::to_string(record->ops) + " " + std::to_string(record->rev)};
}

}  // namespace engine
