#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 sort_metric(const Series &series, const string &mode) {
    if (mode == "mean") {
        return series_mean(series);
    }
    if (mode == "latest") {
        return series_latest(series);
    }
    return series_trend(series);
}

bool row_less(const Series *left, const Series *right, const string &mode) {
    if (mode != "id") {
        const i64 left_value = sort_metric(*left, mode);
        const i64 right_value = sort_metric(*right, mode);
        if (left_value != right_value) {
            return left_value < right_value;
        }
    }
    return left->id < right->id;
}

}  // namespace

CommandResult engine::filter_series(const Registry &registry, const Args &args) {
    Status status = require_args(args, {"min", "max", "sort", "top"},
                                 {"min", "max"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    i64 low = 0;
    i64 high = 0;
    status = parse_value(args.at("min"), low);
    if (status != Status::Ok) {
        return {status, {}};
    }
    status = parse_value(args.at("max"), high);
    if (status != Status::Ok) {
        return {status, {}};
    }
    if (low > high) {
        return {Status::Range, {}};
    }
    string mode = args.count("sort") != 0 ? args.at("sort") : "id";
    for (char &ch : mode) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (mode != "id" && mode != "mean" && mode != "latest" && mode != "trend") {
        return {Status::BadArg, {}};
    }
    int limit = MAX_SERIES;
    if (args.count("top") != 0) {
        status = parse_top(args.at("top"), limit);
        if (status != Status::Ok) {
            return {status, {}};
        }
    }
    vector<const Series *> selected;
    for (const Series *series : registry.ordered()) {
        if (series->values.empty()) {
            continue;
        }
        const i64 mean = series_mean(*series);
        if (low <= mean && mean <= high) {
            selected.push_back(series);
        }
    }
    stable_sort(selected.begin(), selected.end(),
                [&mode](const Series *left, const Series *right) {
                    return row_less(left, right, mode);
                });
    if (selected.size() > static_cast<size_t>(limit)) {
        selected.resize(static_cast<size_t>(limit));
    }
    string header = "RESULT count=" + to_string(selected.size()) +
                    " total=" + to_string(registry.total_points());
    vector<string> lines{header};
    for (const Series *series : selected) {
        lines.push_back(format_row(*series));
    }
    return {Status::Ok, lines};
}
