#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool known_medium(const string& medium) {
    return medium == "food" || medium == "fashion" || medium == "tradition" || medium == "music";
}

bool optional_int(const Fields& fields, const char* key, i64 fallback,
                  i64 minimum, i64 maximum, i64& value) {
    if (fields.count(key) == 0) {
        value = fallback;
        return true;
    }
    return lex_int(fields.at(key), minimum, maximum, value);
}
}  // namespace

Status engine::srch_run(const Registry& registry, const Fields& fields,
                        size_t& matched, vector<Item>& rows) {
    if (!lex_check_keys(fields, {
            "region", "medium", "tag", "min_score", "max_score",
            "year_from", "year_to", "sort", "limit"})) {
        return Status::BadArg;
    }
    string region;
    const string* region_ptr = nullptr;
    if (fields.count("region") != 0) {
        if (!lex_slug(fields.at("region"), 16, region)) {
            return Status::BadArg;
        }
        region_ptr = &region;
    }
    string medium;
    const string* medium_ptr = nullptr;
    if (fields.count("medium") != 0) {
        medium = fields.at("medium");
        if (!known_medium(medium)) {
            return Status::BadArg;
        }
        medium_ptr = &medium;
    }
    string tag;
    const string* tag_ptr = nullptr;
    if (fields.count("tag") != 0) {
        if (!lex_slug(fields.at("tag"), 12, tag)) {
            return Status::BadArg;
        }
        tag_ptr = &tag;
    }
    i64 low = 0;
    i64 high = 10000;
    i64 year_low = 1000;
    i64 year_high = 2100;
    i64 limit = 100;
    if (!optional_int(fields, "min_score", 0, 0, 10000, low) ||
        !optional_int(fields, "max_score", 10000, 0, 10000, high) ||
        !optional_int(fields, "year_from", 1000, 1000, 2100, year_low) ||
        !optional_int(fields, "year_to", 2100, 1000, 2100, year_high) ||
        !optional_int(fields, "limit", 100, 1, 100, limit)) {
        return Status::BadArg;
    }
    string mode = fields.count("sort") == 0 ? "id_asc" : fields.at("sort");
    if (mode != "score_desc" && mode != "score_asc" &&
        mode != "year_asc" && mode != "id_asc") {
        return Status::BadArg;
    }
    if (low > high || year_low > year_high) {
        return Status::BadArg;
    }
    vector<Item> found;
    for (const Item& item : registry.candidates(region_ptr, medium_ptr)) {
        if (item.score < low || item.score > high) {
            continue;
        }
        if (item.year < year_low || item.year > year_high) {
            continue;
        }
        if (tag_ptr != nullptr && find(item.tags.begin(), item.tags.end(), *tag_ptr) == item.tags.end()) {
            continue;
        }
        found.push_back(item);
    }
    sort(found.begin(), found.end(), [&mode](const Item& left, const Item& right) {
        if ((mode == "score_desc" || mode == "score_asc") && left.score != right.score) {
            return mode == "score_desc" ? left.score > right.score : left.score < right.score;
        }
        if (mode == "year_asc" && left.year != right.year) {
            return left.year < right.year;
        }
        return left.ident < right.ident;
    });
    matched = found.size();
    size_t take = min(found.size(), static_cast<size_t>(limit));
    rows.assign(found.begin(), found.begin() + static_cast<ptrdiff_t>(take));
    return Status::Ok;
}
