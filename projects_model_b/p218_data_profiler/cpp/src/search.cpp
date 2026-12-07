#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::filterDatasets(Registry &registry, const Params &params) {
    rejectUnknown(params, {"group", "min_count", "max_missing_bp", "min_mean_x100"});
    string group = params.count("group") != 0 ? decodeLabel(params.at("group")) : "";
    i64 minCount = params.count("min_count") != 0
        ? decodeInt64(params.at("min_count"), "min_count", 0, 20000) : 0;
    i64 maxMissing = params.count("max_missing_bp") != 0
        ? decodeInt64(params.at("max_missing_bp"), "max_missing_bp", 0, 10000) : 10000;
    i64 minMean = params.count("min_mean_x100") != 0
        ? decodeInt64(params.at("min_mean_x100"), "min_mean_x100", -100000000000LL, 100000000000LL)
        : -100000000000LL;
    vector<string> lines;
    i64 matched = 0;
    for (const Dataset *dataset : registry.allSorted()) {
        Stats stats = summarize(*dataset);
        if (!group.empty() && dataset->group != group) {
            continue;
        }
        if (stats.count < minCount || stats.missingBp > maxMissing) {
            continue;
        }
        if (stats.meanX100 < minMean) {
            continue;
        }
        lines.push_back("FILTER id=" + dataset->ident + " name=" + dataset->name
            + " group=" + dataset->group + " count=" + to_string(stats.count)
            + " missing_bp=" + to_string(stats.missingBp)
            + " mean_x100=" + to_string(stats.meanX100));
        matched += 1;
    }
    lines.push_back("OK FILTER matched=" + to_string(matched));
    return lines;
}

vector<string> engine::rankDatasets(Registry &registry, const Params &params) {
    rejectUnknown(params, {"metric", "top"});
    if (params.count("metric") == 0) {
        throw ProtocolError("BAD_ARG");
    }
    string metric = params.at("metric");
    for (char &ch : metric) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (!metricIsValid(metric)) {
        throw ProtocolError("BAD_ARG");
    }
    i64 top = params.count("top") != 0 ? decodeInt64(params.at("top"), "top", 1, 100) : 3;
    vector<pair<i64, string>> ranked;
    for (const Dataset *dataset : registry.allSorted()) {
        ranked.push_back(make_pair(metricValue(summarize(*dataset), metric), dataset->ident));
    }
    sort(ranked.begin(), ranked.end(), [](const pair<i64, string> &left, const pair<i64, string> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        return left.second < right.second;
    });
    vector<string> lines;
    size_t chosen = min(static_cast<size_t>(top), ranked.size());
    for (size_t index = 0; index < chosen; ++index) {
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + ranked[index].second
            + " metric=" + metric + " value=" + to_string(ranked[index].first));
    }
    lines.push_back("OK RANK ranked=" + to_string(chosen));
    return lines;
}
