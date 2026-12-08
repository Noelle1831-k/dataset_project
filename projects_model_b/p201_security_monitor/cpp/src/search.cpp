#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string lowerText(const string &value) {
    string text = value;
    for (char &ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

}  // namespace

FilterQuery engine::parseFilter(const Pairs &pairs) {
    requireKeys(pairs, Lines{}, Lines{"proto", "min_score", "max_score", "sort", "order", "limit"});
    FilterQuery query;
    if (pairs.count("proto") > 0) {
        query.hasProto = true;
        query.proto = validateProto(pairs.at("proto"));
    }
    if (pairs.count("min_score") > 0) {
        query.minScore = parseDecimal(pairs.at("min_score"), 0, 10000);
    }
    if (pairs.count("max_score") > 0) {
        query.maxScore = parseDecimal(pairs.at("max_score"), 0, 10000);
    }
    if (pairs.count("sort") > 0) {
        query.sortKey = lowerText(pairs.at("sort"));
    }
    if (query.sortKey != "score" && query.sortKey != "bytes" && query.sortKey != "id") {
        throw LexError("BAD_ARG");
    }
    if (pairs.count("order") > 0) {
        query.order = lowerText(pairs.at("order"));
    }
    if (query.order != "asc" && query.order != "desc") {
        throw LexError("BAD_ARG");
    }
    if (pairs.count("limit") > 0) {
        query.hasLimit = true;
        query.limit = parseDecimal(pairs.at("limit"), 0, 100000);
    }
    return query;
}

bool engine::matches(const Flow &flow, const FilterQuery &query) {
    if (query.hasProto && flow.proto != query.proto) {
        return false;
    }
    return flow.score >= query.minScore && flow.score <= query.maxScore;
}

vector<Flow> engine::sortFlows(vector<Flow> flows, const string &sortKey, const string &order) {
    sort(flows.begin(), flows.end(), [&](const Flow &left, const Flow &right) {
        i64 primary = 0;
        if (sortKey == "id") {
            primary = static_cast<i64>(left.id.compare(right.id));
        } else if (sortKey == "bytes") {
            primary = left.bytes - right.bytes;
        } else {
            primary = left.score - right.score;
        }
        if (order == "desc") {
            primary = -primary;
        }
        if (primary != 0) {
            return primary < 0;
        }
        return left.id < right.id;
    });
    return flows;
}

vector<Flow> engine::applyFilter(const vector<Flow> &flows, const FilterQuery &query) {
    vector<Flow> selected;
    for (const Flow &flow : flows) {
        if (matches(flow, query)) {
            selected.push_back(flow);
        }
    }
    return sortFlows(selected, query.sortKey, query.order);
}

vector<Flow> engine::leaderboard(const vector<Flow> &flows, i64 limit) {
    vector<Flow> ranked = flows;
    sort(ranked.begin(), ranked.end(), [](const Flow &left, const Flow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.bytes != right.bytes) {
            return left.bytes > right.bytes;
        }
        return left.id < right.id;
    });
    vector<Flow> top;
    for (size_t index = 0; index < ranked.size() && static_cast<i64>(index) < limit; ++index) {
        top.push_back(ranked[index]);
    }
    return top;
}
