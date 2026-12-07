#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

namespace {
const vector<string> kSearchKeys = {
    "category", "min_price", "max_price", "min_rating", "sort", "limit"};
const vector<string> kLeaderKeys = {"category", "k"};

SearchQuery parse_search(const vector<string> &args) {
    SearchQuery query;
    vector<string> seen;
    for (const string &raw : args) {
        auto option = parse_option(raw, kSearchKeys);
        if (find(seen.begin(), seen.end(), option.first) != seen.end()) {
            throw ProtocolError("SYNTAX", "duplicate option");
        }
        seen.push_back(option.first);
        if (option.first == "category") {
            query.category = parse_word(option.second, 24);
        } else if (option.first == "min_price") {
            query.min_price = parse_int(option.second, 0, 100000000);
        } else if (option.first == "max_price") {
            query.max_price = parse_int(option.second, 0, 100000000);
        } else if (option.first == "min_rating") {
            query.min_rating = parse_int(option.second, 0, 50000);
        } else if (option.first == "sort") {
            query.sort = parse_enum(option.second, {"price", "rating", "name", "id"});
        } else {
            query.limit = parse_int(option.second, 1, 100);
        }
    }
    if (query.min_price > query.max_price) {
        throw ProtocolError("ARG", "inverted price range");
    }
    return query;
}

bool matches(const Product &item, const SearchQuery &query) {
    return (!query.category.has_value() || item.category == *query.category) &&
           item.price >= query.min_price && item.price <= query.max_price &&
           item.rating >= query.min_rating;
}

string render_item(const Product &item, bool numbered = false, i64 rank = 0) {
    if (numbered) {
        return "RANK=" + to_string(rank) + " id=" + item.pid +
               " rating=" + to_string(item.rating) + " price=" + to_string(item.price);
    }
    return "ITEM id=" + item.pid + " name=" + item.name + " category=" + item.category +
           " price=" + to_string(item.price) + " stock=" + to_string(item.stock) +
           " rating=" + to_string(item.rating);
}
}  // namespace

vector<string> run_search(const Registry &registry, const vector<string> &args) {
    SearchQuery query = parse_search(args);
    vector<Product> hits;
    for (const Product &item : registry.all()) {
        if (matches(item, query)) {
            hits.push_back(item);
        }
    }
    sort(hits.begin(), hits.end(), [&query](const Product &a, const Product &b) {
        if (query.sort == "price") {
            if (a.price != b.price) return a.price < b.price;
            if (a.rating != b.rating) return a.rating > b.rating;
        } else if (query.sort == "rating") {
            if (a.rating != b.rating) return a.rating > b.rating;
            if (a.price != b.price) return a.price < b.price;
        } else if (query.sort == "name") {
            if (a.name != b.name) return a.name < b.name;
        }
        return a.pid < b.pid;
    });
    if (static_cast<i64>(hits.size()) > query.limit) {
        hits.resize(static_cast<size_t>(query.limit));
    }
    vector<string> lines{"COUNT " + to_string(hits.size())};
    for (const Product &item : hits) {
        lines.push_back(render_item(item));
    }
    return lines;
}

vector<string> run_leaderboard(const Registry &registry, const vector<string> &args) {
    optional<string> category;
    i64 k = 5;
    vector<string> seen;
    for (const string &raw : args) {
        auto option = parse_option(raw, kLeaderKeys);
        if (find(seen.begin(), seen.end(), option.first) != seen.end()) {
            throw ProtocolError("SYNTAX", "duplicate option");
        }
        seen.push_back(option.first);
        if (option.first == "category") {
            category = parse_word(option.second, 24);
        } else {
            k = parse_int(option.second, 1, 100);
        }
    }
    vector<Product> hits;
    for (const Product &item : registry.all()) {
        if (!category.has_value() || item.category == *category) {
            hits.push_back(item);
        }
    }
    sort(hits.begin(), hits.end(), [](const Product &a, const Product &b) {
        if (a.rating != b.rating) return a.rating > b.rating;
        if (a.price != b.price) return a.price < b.price;
        if (a.name != b.name) return a.name < b.name;
        return a.pid < b.pid;
    });
    if (static_cast<i64>(hits.size()) > k) {
        hits.resize(static_cast<size_t>(k));
    }
    vector<string> lines{"LEADERBOARD " + to_string(hits.size())};
    for (size_t index = 0; index < hits.size(); ++index) {
        lines.push_back(render_item(hits[index], true, static_cast<i64>(index + 1)));
    }
    return lines;
}
}  // namespace engine
