#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> sort_keys = {"id", "risk", "severity", "confidence"};
bool numeric_key(const string &key) { return key == "severity" || key == "confidence"; }
bool text_key(const string &key) {
    return key == "status" || key == "source" || key == "category";
}
bool text_value(const string &key, const string &value) {
    if (key == "status") return value == "open" || value == "triage" || value == "closed";
    if (key == "source") return value == "net" || value == "log" || value == "user" || value == "host";
    return value == "malware" || value == "phish" || value == "intrusion" || value == "anomaly" || value == "exfil";
}
bool compare_num(i64 left, const string &op, i64 right) {
    if (op == "=") return left == right;
    if (op == ">=") return left >= right;
    if (op == "<=") return left <= right;
    if (op == ">") return left > right;
    return left < right;
}
bool matches(const Threat &threat, const Comparison &predicate) {
    if (predicate.key == "severity") return compare_num(threat.severity, predicate.op, stoll(predicate.value));
    if (predicate.key == "confidence") return compare_num(threat.confidence, predicate.op, stoll(predicate.value));
    if (predicate.op != "=") return false;
    if (predicate.key == "status") return threat.status == predicate.value;
    if (predicate.key == "source") return threat.source == predicate.value;
    return threat.category == predicate.value;
}
bool id_less(const Threat &left, const Threat &right) { return left.id < right.id; }
}

FilterSpec engine::parse_filter(const vector<string> &tokens) {
    FilterSpec spec;
    for (const string &token : tokens) {
        Comparison item = comparison(token);
        if (item.key == "sort" || item.key == "order" || item.key == "limit") {
            if (item.op != "=") fail("syntax");
            if (item.key == "limit") spec.limit = static_cast<int>(parse_int(item.value, 1, 1000));
            else if (item.key == "order" && (item.value == "asc" || item.value == "desc")) spec.order = item.value;
            else if (item.key == "sort" && find(sort_keys.begin(), sort_keys.end(), item.value) != sort_keys.end()) spec.sort = item.value;
            else fail("value");
        } else if (numeric_key(item.key)) {
            parse_int(item.value, item.key == "severity" ? 1 : 0, item.key == "severity" ? 10 : 100);
            spec.predicates.push_back(item);
        } else if (text_key(item.key) && item.op == "=" && text_value(item.key, item.value)) {
            spec.predicates.push_back(item);
        } else fail("syntax");
    }
    return spec;
}

i64 engine::rank_value(const Threat &threat, const string &key) {
    if (key == "risk") return threat.risk();
    if (key == "severity") return threat.severity;
    return threat.confidence;
}

vector<Threat> engine::filter_rows(const Registry &registry, const vector<string> &tokens) {
    const FilterSpec spec = parse_filter(tokens);
    vector<Threat> rows = registry.all();
    rows.erase(remove_if(rows.begin(), rows.end(), [&](const Threat &threat) {
        for (const Comparison &predicate : spec.predicates) if (!matches(threat, predicate)) return true;
        return false;
    }), rows.end());
    stable_sort(rows.begin(), rows.end(), id_less);
    if (spec.sort == "id") {
        if (spec.order == "desc") stable_sort(rows.begin(), rows.end(), [](const Threat &a, const Threat &b) { return b.id < a.id; });
    } else {
        stable_sort(rows.begin(), rows.end(), [&](const Threat &a, const Threat &b) {
            const i64 left = rank_value(a, spec.sort), right = rank_value(b, spec.sort);
            return spec.order == "desc" ? left > right : left < right;
        });
    }
    if (spec.limit >= 0 && static_cast<size_t>(spec.limit) < rows.size()) rows.resize(static_cast<size_t>(spec.limit));
    return rows;
}

Board engine::leaderboard(const Registry &registry, const map<string, string> &fields) {
    if (fields.empty()) fail("arg");
    for (const auto &entry : fields) if (entry.first != "metric" && entry.first != "top") fail("arg");
    const string metric = fields.count("metric") ? fields.at("metric") : "risk";
    const i64 top = fields.count("top") ? parse_int(fields.at("top"), 1, 100) : 5;
    if (metric != "risk" && metric != "severity" && metric != "confidence") fail("value");
    vector<Threat> rows = registry.all();
    stable_sort(rows.begin(), rows.end(), id_less);
    stable_sort(rows.begin(), rows.end(), [&](const Threat &a, const Threat &b) {
        return rank_value(a, metric) > rank_value(b, metric);
    });
    if (static_cast<size_t>(top) < rows.size()) rows.resize(static_cast<size_t>(top));
    return Board{rows, metric};
}
