#include "common.hpp"

namespace engine {

using namespace std;

static bool matches(const Node &node, const FilterQuery &query) {
    if (query.has_zone && node.zone != query.zone) {
        return false;
    }
    if (query.has_kind && node.kind != query.kind) {
        return false;
    }
    if (query.has_state && node.state != query.state) {
        return false;
    }
    return node.risk >= query.min_risk && node.risk <= query.max_risk;
}

static int compare_nodes(const Node &left, const Node &right, const string &field,
                         const string &order) {
    i64 a = 0;
    i64 b = 0;
    string text_a;
    string text_b;
    bool numeric = field == "risk";
    if (numeric) {
        a = left.risk;
        b = right.risk;
    } else {
        text_a = field == "zone" ? left.zone : left.id;
        text_b = field == "zone" ? right.zone : right.id;
    }
    bool equal = numeric ? a == b : text_a == text_b;
    if (!equal) {
        int value = numeric ? (a < b ? -1 : 1) : (text_a < text_b ? -1 : 1);
        return order == "asc" ? value : -value;
    }
    if (left.id == right.id) {
        return 0;
    }
    return left.id < right.id ? -1 : 1;
}

FilterQuery parse_filter(const map<string, string> &pairs) {
    const vector<string> allowed = {"zone", "kind", "state", "minrisk", "maxrisk",
                                    "sort", "order", "limit"};
    require_keys(pairs, allowed, {});
    FilterQuery query;
    if (pairs.count("zone") != 0) {
        if (!valid_token(pairs.at("zone"), 16)) {
            throw Error{Status::BadValue};
        }
        query.has_zone = true;
        query.zone = pairs.at("zone");
    }
    if (pairs.count("kind") != 0) {
        query.has_kind = true;
        query.kind = to_upper(pairs.at("kind"));
        if (query.kind != "EDGE" && query.kind != "CORE" && query.kind != "DB" &&
            query.kind != "IOT" && query.kind != "USER") {
            throw Error{Status::BadValue};
        }
    }
    if (pairs.count("state") != 0) {
        query.has_state = true;
        query.state = parse_state(pairs.at("state"));
    }
    if (pairs.count("minrisk") != 0) {
        query.has_min = true;
        query.min_risk = bounded_int(pairs.at("minrisk"), 0, 1000);
    }
    if (pairs.count("maxrisk") != 0) {
        query.has_max = true;
        query.max_risk = bounded_int(pairs.at("maxrisk"), 0, 1000);
    }
    if (query.min_risk > query.max_risk) {
        throw Error{Status::BadValue};
    }
    if (pairs.count("sort") != 0) {
        query.sort = pairs.at("sort");
        if (query.sort != "id" && query.sort != "risk" && query.sort != "zone") {
            throw Error{Status::BadValue};
        }
    }
    if (pairs.count("order") != 0) {
        query.order = pairs.at("order");
        if (query.order != "asc" && query.order != "desc") {
            throw Error{Status::BadValue};
        }
    }
    if (pairs.count("limit") != 0) {
        query.limit = bounded_int(pairs.at("limit"), 0, 1000);
    }
    return query;
}

vector<string> run_filter(const Registry &registry, const map<string, string> &pairs) {
    FilterQuery query = parse_filter(pairs);
    vector<Node> found;
    for (const Node &node : registry.all()) {
        if (matches(node, query)) {
            found.push_back(node);
        }
    }
    std::sort(found.begin(), found.end(), [&query](const Node &left, const Node &right) {
        return compare_nodes(left, right, query.sort, query.order) < 0;
    });
    size_t shown = query.limit == 0 ? found.size() :
        std::min(found.size(), static_cast<size_t>(query.limit));
    vector<string> lines = {"FILTER matched=" + to_string(found.size()) +
                            " shown=" + to_string(shown)};
    for (size_t index = 0; index < shown; index += 1) {
        lines.push_back(format_node(found[index]));
    }
    return lines;
}

} // namespace engine
