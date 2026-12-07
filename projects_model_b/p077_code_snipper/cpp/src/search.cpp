#include "common.hpp"

using namespace std;
using namespace engine;

string engine::validate_tag(const string &raw) {
    if (raw.empty() || static_cast<int>(raw.size()) > TAG_MAX) fail(Status::BadTags);
    for (unsigned char ch : raw) {
        if (!isalnum(ch) && ch != '_' && ch != '-') fail(Status::BadTags);
    }
    return raw;
}

FilterQuery engine::parse_filter(const Fields &fields) {
    reject_unknown(fields, {"lang", "tag", "min_quality", "max_lines", "sort", "order", "limit"});
    FilterQuery query;
    if (fields.has("lang")) query.lang = validate_lang(fields.at("lang"));
    if (fields.has("tag")) query.tag = validate_tag(fields.at("tag"));
    if (fields.has("min_quality")) query.min_quality = get_int(fields, "min_quality", 0, 100);
    if (fields.has("max_lines")) query.max_lines = get_int(fields, "max_lines", 0, MAX_LINES);
    if (fields.has("sort")) query.sort = fields.at("sort");
    if (query.sort != "quality" && query.sort != "lines" && query.sort != "id" && query.sort != "title") {
        fail(Status::BadArg);
    }
    if (fields.has("order")) query.order = fields.at("order");
    if (query.order != "asc" && query.order != "desc") fail(Status::BadArg);
    if (fields.has("limit")) query.limit = get_int(fields, "limit", 0, 10000);
    return query;
}

FilterResult engine::filter_items(const vector<Snippet> &items, const Fields &fields) {
    const FilterQuery query = parse_filter(fields);
    FilterResult result;
    for (const Snippet &snippet : items) {
        if (query.lang && snippet.lang != query.lang.value()) continue;
        if (query.tag) {
            bool found = false;
            for (const string &tag : tag_list(snippet)) {
                if (tag == query.tag.value()) found = true;
            }
            if (!found) continue;
        }
        if (snippet.quality < query.min_quality) continue;
        if (snippet.lines > query.max_lines) continue;
        result.rows.push_back(snippet);
    }
    result.total = result.rows.size();
    stable_sort(result.rows.begin(), result.rows.end(), [](const Snippet &left, const Snippet &right) {
        return left.ident < right.ident;
    });
    const bool ascending = query.order == "asc";
    stable_sort(result.rows.begin(), result.rows.end(), [&query, ascending](const Snippet &left, const Snippet &right) {
        if (query.sort == "title") {
            if (left.title == right.title) return false;
            return ascending ? left.title < right.title : left.title > right.title;
        }
        i64 a = left.ident;
        i64 b = right.ident;
        if (query.sort == "quality") {
            a = left.quality;
            b = right.quality;
        } else if (query.sort == "lines") {
            a = left.lines;
            b = right.lines;
        }
        if (a == b) return false;
        return ascending ? a < b : a > b;
    });
    if (query.limit >= 0 && static_cast<size_t>(query.limit) < result.rows.size()) {
        result.rows.resize(static_cast<size_t>(query.limit));
    }
    return result;
}

RankResult engine::leaderboard(const vector<Snippet> &items, const Fields &fields) {
    reject_unknown(fields, {"lang", "limit"});
    optional<string> lang;
    if (fields.has("lang") && fields.at("lang") != "*") lang = validate_lang(fields.at("lang"));
    const i64 limit = fields.has("limit") ? get_int(fields, "limit", 0, 10000) : 5;
    RankResult result;
    for (const Snippet &snippet : items) {
        if (lang && snippet.lang != lang.value()) continue;
        result.rows.push_back(snippet);
    }
    sort(result.rows.begin(), result.rows.end(), [](const Snippet &left, const Snippet &right) {
        if (left.quality != right.quality) return left.quality > right.quality;
        if (left.lines != right.lines) return left.lines > right.lines;
        return left.ident < right.ident;
    });
    result.total = result.rows.size();
    if (static_cast<size_t>(limit) < result.rows.size()) result.rows.resize(static_cast<size_t>(limit));
    return result;
}
