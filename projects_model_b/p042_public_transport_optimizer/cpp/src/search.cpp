#include "common.hpp"
using namespace std;
using namespace engine;
static string searchMode(const Fields &fields) {
    string mode = lexMode(fields.at("mode"));
    if (mode != "ALL" && find(MODES.begin(), MODES.end(), mode) == MODES.end()) {
        throw Error("ERR_ARG");
    }
    return mode;
}
int engine::searchCompare(const Route &left, const Route &right, const string &ordering) {
    if (ordering == "score") {
        i64 lhs = domScore(left);
        i64 rhs = domScore(right);
        if (lhs != rhs) return lhs > rhs ? -1 : 1;
    }
    if (ordering == "score" || ordering == "time") {
        if (left.minutes != right.minutes) return left.minutes < right.minutes ? -1 : 1;
    }
    if (ordering == "score" || ordering == "time" || ordering == "fare") {
        if (left.fare != right.fare) return left.fare < right.fare ? -1 : 1;
    }
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
}
string engine::searchFilter(Registry &registry, const Tokens &tokens) {
    Fields fields = lexFields(tokens,
        {"mode", "max_minutes", "max_fare", "max_transfers", "sort"},
        {"mode", "max_minutes", "max_fare", "max_transfers"});
    string mode = searchMode(fields);
    int minutes = lexInt(fields.at("max_minutes"), 1, 1440);
    int fare = lexInt(fields.at("max_fare"), 0, 100000);
    int transfers = lexInt(fields.at("max_transfers"), 0, 10);
    string ordering = fields.count("sort") ? fields.at("sort") : "score";
    if (ordering != "score" && ordering != "time" && ordering != "fare" && ordering != "id") {
        throw Error("ERR_ARG");
    }
    vector<Route> hits;
    for (const Route &route : registry.all()) {
        if ((mode == "ALL" || route.mode == mode)
            && route.minutes <= minutes && route.fare <= fare
            && route.transfers <= transfers) hits.push_back(route);
    }
    sort(hits.begin(), hits.end(), [&ordering](const Route &left, const Route &right) {
        return searchCompare(left, right, ordering) < 0;
    });
    ostringstream out;
    out << "FILTER count=" << hits.size() << " ids=";
    if (hits.empty()) out << "-";
    for (size_t i = 0; i < hits.size(); ++i) {
        if (i != 0) out << ",";
        out << hits[i].id;
    }
    return out.str();
}
string engine::searchRank(Registry &registry, const Tokens &tokens) {
    Fields fields = lexFields(tokens, {"mode", "k"}, {"mode", "k"});
    string mode = searchMode(fields);
    int limit = lexInt(fields.at("k"), 1, 50);
    vector<Route> hits;
    for (const Route &route : registry.all()) {
        if (mode == "ALL" || route.mode == mode) hits.push_back(route);
    }
    if (hits.empty()) throw Error("ERR_EMPTY");
    sort(hits.begin(), hits.end(), [](const Route &left, const Route &right) {
        return searchCompare(left, right, "score") < 0;
    });
    size_t chosen = min<size_t>(hits.size(), static_cast<size_t>(limit));
    ostringstream out;
    out << "RANK count=" << chosen << " ids=";
    for (size_t i = 0; i < chosen; ++i) {
        if (i != 0) out << ",";
        out << hits[i].id << ":" << domScore(hits[i]);
    }
    return out.str();
}
