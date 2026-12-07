#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Row {
    Dataset dataset;
    Stats stats;
};

void validate_keys(const map<string, string> &args, initializer_list<const char *> allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) throw LexError("SYNTAX");
    }
}

bool by_score_desc(const Row &left, const Row &right) {
    if (left.stats.maxScore != right.stats.maxScore) {
        return left.stats.maxScore > right.stats.maxScore;
    }
    return left.dataset.ident < right.dataset.ident;
}

bool by_metric_desc(const Row &left, const Row &right, const string &mode) {
    const int leftValue = metric_value(left.stats, mode);
    const int rightValue = metric_value(right.stats, mode);
    if (leftValue != rightValue) return leftValue > rightValue;
    return left.dataset.ident < right.dataset.ident;
}

}  // namespace

vector<string> engine::filter_datasets(const Registry &registry,
                                       const map<string, string> &args) {
    validate_keys(args, {"min_score", "max_score", "limit"});
    if (!args.count("min_score")) throw LexError("BAD_ARG");
    const i64 minimum = decode_int(args.at("min_score"), 0, 10000);
    const i64 maximum = decode_int(args.count("max_score") ? args.at("max_score") : "10000", 0, 10000);
    const i64 limit = decode_int(args.count("limit") ? args.at("limit") : "10", 1, 64);
    if (minimum > maximum) throw LexError("BAD_ARG");
    vector<Row> rows;
    for (const Dataset &dataset : registry.all()) {
        Stats stats = compute_stats(dataset);
        if (minimum <= stats.maxScore && stats.maxScore <= maximum) {
            rows.push_back(Row{dataset, stats});
        }
    }
    sort(rows.begin(), rows.end(), by_score_desc);
    vector<string> lines;
    for (size_t index = 0; index < rows.size() && index < static_cast<size_t>(limit); ++index) {
        lines.push_back(format_filter_row(rows[index].dataset, rows[index].stats));
    }
    lines.push_back("FILTER count=" + to_string(rows.size()));
    return lines;
}

vector<string> engine::rank_datasets(const Registry &registry,
                                     const map<string, string> &args) {
    validate_keys(args, {"k", "by"});
    const i64 requested = decode_int(args.count("k") ? args.at("k") : "5", 1, 64);
    const string mode = args.count("by") ? args.at("by") : "max";
    if (mode != "max" && mode != "rate" && mode != "anomalies") {
        throw LexError("BAD_ARG");
    }
    vector<Row> rows;
    for (const Dataset &dataset : registry.all()) {
        rows.push_back(Row{dataset, compute_stats(dataset)});
    }
    sort(rows.begin(), rows.end(),
         [&mode](const Row &left, const Row &right) { return by_metric_desc(left, right, mode); });
    vector<string> lines;
    for (size_t index = 0; index < rows.size() && index < static_cast<size_t>(requested); ++index) {
        lines.push_back(format_rank_row(static_cast<int>(index + 1), rows[index].dataset,
                                       rows[index].stats, mode));
    }
    lines.push_back("RANK count=" + to_string(rows.size()));
    return lines;
}
