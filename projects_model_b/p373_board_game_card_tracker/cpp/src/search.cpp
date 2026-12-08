#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 queryInt(const map<string, string> &query, const string &key, i64 fallback) {
    auto found = query.find(key);
    return found == query.end() ? fallback : stoll(found->second);
}

bool matches(const Card &card, const map<string, string> &query) {
    if (query.count("id") && card.id != query.at("id")) return false;
    if (query.count("name") && card.name != query.at("name")) return false;
    if (query.count("folder") && card.folder != query.at("folder")) return false;
    if (query.count("tag") && card.tag != query.at("tag")) return false;
    if (query.count("cond") && card.condition != normalizeCondition(query.at("cond"))) {
        return false;
    }
    if (card.qty < queryInt(query, "minqty", 1)) return false;
    if (card.qty > queryInt(query, "maxqty", 999)) return false;
    if (card.value < queryInt(query, "minvalue", 0)) return false;
    if (card.value > queryInt(query, "maxvalue", 9999)) return false;
    return true;
}

int comparePrimary(const Card &left, const Card &right, const string &key) {
    if (key == "name") {
        if (left.name < right.name) return -1;
        if (left.name > right.name) return 1;
        return 0;
    }
    if (key == "id") {
        if (left.id < right.id) return -1;
        if (left.id > right.id) return 1;
        return 0;
    }
    i64 a = key == "value" ? left.value : key == "qty" ? left.qty
            : key == "cond" ? conditionWeight(left.condition) : left.score();
    i64 b = key == "value" ? right.value : key == "qty" ? right.qty
            : key == "cond" ? conditionWeight(right.condition) : right.score();
    return a < b ? -1 : a > b ? 1 : 0;
}
}  // namespace

vector<string> engine::searchCards(const Registry &registry,
                                   const map<string, string> &query) {
    string key = query.count("sort") ? query.at("sort") : "id";
    string order = query.count("order") ? query.at("order") : "asc";
    vector<Card> hits;
    for (const Card &card : registry.allCards()) {
        if (matches(card, query)) {
            hits.push_back(card);
        }
    }
    sort(hits.begin(), hits.end(), [&](const Card &left, const Card &right) {
        int primary = comparePrimary(left, right, key);
        if (primary == 0) {
            return left.id < right.id;
        }
        return order == "desc" ? primary > 0 : primary < 0;
    });
    size_t limit = static_cast<size_t>(queryInt(query, "limit", 100));
    if (hits.size() > limit) {
        hits.resize(limit);
    }
    vector<string> lines = {"SEARCH count=" + to_string(hits.size())};
    for (const Card &card : hits) {
        lines.push_back(card.line());
    }
    return lines;
}
