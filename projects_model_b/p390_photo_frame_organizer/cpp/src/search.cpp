#include "common.hpp"

using namespace std;

namespace engine {

static bool compare_ids(const string &left, const string &right) {
    return left < right;
}

i64 decode_version(const string &value) {
    return decode_int(value, 0, 100000);
}

static i64 sort_number(const Frame &frame, const string &key) {
    if (key == "rating") return frame.rating;
    if (key == "width") return frame.width;
    if (key == "height") return frame.height;
    if (key == "area") return frame.area();
    return 0;
}

FilterSpec parse_filter(const Pairs &pairs) {
    for (const auto &entry : pairs) {
        const string &key = entry.first;
        if (key != "theme" && key != "status" && key != "tag" &&
            key != "min_width" && key != "max_width" && key != "min_height" &&
            key != "max_height" && key != "min_rating" && key != "max_rating" &&
            key != "min_area" && key != "max_area" && key != "sort" &&
            key != "order" && key != "limit") {
            throw ParseError(Status::BadArg);
        }
    }
    FilterSpec criteria;
    if (pairs.count("theme") != 0) criteria.theme = decode_token(pairs.at("theme"), 16);
    if (pairs.count("status") != 0) {
        if (pairs.at("status") != "active" && pairs.at("status") != "retired") {
            throw ParseError(Status::BadArg);
        }
        criteria.status = pairs.at("status");
    }
    if (pairs.count("tag") != 0) criteria.tag = decode_token(pairs.at("tag"), 12);
    const map<string, pair<i64, i64>> bounds{
        {"min_width", {1, 2000}}, {"max_width", {1, 2000}},
        {"min_height", {1, 2000}}, {"max_height", {1, 2000}},
        {"min_rating", {0, 100}}, {"max_rating", {0, 100}},
        {"min_area", {1, 4000000}}, {"max_area", {1, 4000000}},
        {"limit", {0, 100}},
    };
    for (const auto &entry : bounds) {
        if (pairs.count(entry.first) != 0) {
            i64 number = decode_int(pairs.at(entry.first), entry.second.first,
                                    entry.second.second);
            if (entry.first == "min_width") criteria.min_width = number;
            if (entry.first == "max_width") criteria.max_width = number;
            if (entry.first == "min_height") criteria.min_height = number;
            if (entry.first == "max_height") criteria.max_height = number;
            if (entry.first == "min_rating") criteria.min_rating = number;
            if (entry.first == "max_rating") criteria.max_rating = number;
            if (entry.first == "min_area") criteria.min_area = number;
            if (entry.first == "max_area") criteria.max_area = number;
            if (entry.first == "limit") criteria.limit = number;
        }
    }
    criteria.sort_key = pairs.count("sort") == 0 ? "id" : pairs.at("sort");
    if (criteria.sort_key != "id" && criteria.sort_key != "rating" &&
        criteria.sort_key != "width" && criteria.sort_key != "height" &&
        criteria.sort_key != "area") {
        throw ParseError(Status::BadArg);
    }
    string order = pairs.count("order") == 0 ? "asc" : pairs.at("order");
    if (order != "asc" && order != "desc") throw ParseError(Status::BadArg);
    criteria.descending = order == "desc";
    return criteria;
}

bool matches(const Frame &frame, const FilterSpec &criteria) {
    if (criteria.theme && frame.theme != *criteria.theme) return false;
    if (criteria.status && frame.status != *criteria.status) return false;
    if (criteria.tag && find(frame.tags.begin(), frame.tags.end(), *criteria.tag) ==
                            frame.tags.end()) {
        return false;
    }
    if (criteria.min_width && frame.width < *criteria.min_width) return false;
    if (criteria.max_width && frame.width > *criteria.max_width) return false;
    if (criteria.min_height && frame.height < *criteria.min_height) return false;
    if (criteria.max_height && frame.height > *criteria.max_height) return false;
    if (criteria.min_rating && frame.rating < *criteria.min_rating) return false;
    if (criteria.max_rating && frame.rating > *criteria.max_rating) return false;
    if (criteria.min_area && frame.area() < *criteria.min_area) return false;
    if (criteria.max_area && frame.area() > *criteria.max_area) return false;
    return true;
}

vector<Frame> filter_frames(const vector<Frame> &frames, const FilterSpec &criteria) {
    vector<Frame> selected;
    for (const Frame &frame : frames) {
        if (matches(frame, criteria)) selected.push_back(frame);
    }
    i64 direction = criteria.descending ? -1 : 1;
    sort(selected.begin(), selected.end(), [&](const Frame &left, const Frame &right) {
        if (criteria.sort_key == "id") {
            if (left.id != right.id) return compare_ids(left.id, right.id) ? direction > 0
                                                                          : direction < 0;
            return false;
        }
        i64 a = sort_number(left, criteria.sort_key);
        i64 b = sort_number(right, criteria.sort_key);
        if (a != b) return direction > 0 ? a < b : a > b;
        return left.id < right.id;
    });
    if (criteria.limit < static_cast<i64>(selected.size())) {
        selected.resize(static_cast<size_t>(criteria.limit));
    }
    return selected;
}

void parse_leaderboard(const Pairs &pairs, string &metric, i64 &top) {
    for (const auto &entry : pairs) {
        if (entry.first != "metric" && entry.first != "top") {
            throw ParseError(Status::BadArg);
        }
    }
    metric = pairs.count("metric") == 0 ? "rating" : pairs.at("metric");
    if (metric != "rating" && metric != "area" && metric != "width" &&
        metric != "height") {
        throw ParseError(Status::BadArg);
    }
    top = pairs.count("top") == 0 ? 3 : decode_int(pairs.at("top"), 1, 50);
}

vector<RankRow> top_frames(const vector<Frame> &frames, const string &metric, i64 top) {
    vector<RankRow> valued;
    for (const Frame &frame : frames) {
        valued.push_back(RankRow{0, frame, sort_number(frame, metric)});
    }
    sort(valued.begin(), valued.end(), [](const RankRow &left, const RankRow &right) {
        if (left.value != right.value) return left.value > right.value;
        return left.frame.id < right.frame.id;
    });
    if (top < static_cast<i64>(valued.size())) valued.resize(static_cast<size_t>(top));
    for (size_t index = 0; index < valued.size(); ++index) {
        valued[index].position = static_cast<i64>(index) + 1;
    }
    return valued;
}

} // namespace engine
