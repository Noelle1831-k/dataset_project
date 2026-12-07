#include "common.hpp"

namespace engine {

namespace {

i64 median_of(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 p90_of(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    i64 count = static_cast<i64>(ordered.size());
    i64 index = (9 * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    return ordered[static_cast<std::size_t>(index)];
}

}  // namespace

MetricsBundle compute_metrics(const std::vector<Archive> &items) {
    MetricsBundle bundle;
    std::vector<i64> sizes;
    for (const Archive &archive : items) {
        sizes.push_back(archive.size);
        bundle.units += effective_mb(archive);
        bundle.total += archive.size;
    }
    bundle.count = static_cast<i64>(items.size());
    bundle.mean = bundle.count > 0 ? bundle.total / bundle.count : 0;
    bundle.median = median_of(sizes);
    bundle.p90 = p90_of(sizes);
    if (bundle.median > 0) {
        for (i64 size : sizes) {
            if (size > 2 * bundle.median) {
                bundle.outliers += 1;
            }
        }
    }
    for (const Archive &archive : items) {
        if (archive.mode == "FULL") {
            bundle.full += 1;
        }
    }
    bundle.incr = bundle.count - bundle.full;
    if (!sizes.empty()) {
        bundle.max = *std::max_element(sizes.begin(), sizes.end());
        bundle.min = *std::min_element(sizes.begin(), sizes.end());
    }
    return bundle;
}

std::string render_report(const MetricsBundle &bundle) {
    std::ostringstream out;
    out << "REPORT " << bundle.count << " " << bundle.total << " "
        << bundle.units << " " << bundle.mean << " " << bundle.median << " "
        << bundle.p90 << " " << bundle.max << " " << bundle.min << " "
        << bundle.outliers << " " << bundle.full << " " << bundle.incr;
    return out.str();
}

std::vector<std::string> render_rows(const std::vector<Archive> &rows) {
    std::vector<std::string> lines;
    std::ostringstream head;
    head << "FILTER " << rows.size();
    lines.push_back(head.str());
    for (const Archive &archive : rows) {
        std::ostringstream row;
        row << "ROW " << archive.ident << " " << archive.target << " "
            << archive.mode << " " << archive.size << " " << archive.ratio;
        lines.push_back(row.str());
    }
    return lines;
}

}  // namespace engine
