#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status srch_filter(const vector<Photo> &photos,
                   const map<string, string> &pairs,
                   size_t &match_count, vector<Photo> &rows) {
    const vector<string> fields{"bg_style", "state", "min_score", "max_score",
                                "sort", "order", "limit"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return status;
    i64 min_score = 0;
    i64 max_score = 10000;
    if (pairs.count("min_score") > 0) {
        status = lex_decode_int(pairs.at("min_score"), 0, 10000, min_score);
        if (status != Status::Ok) return status;
    }
    if (pairs.count("max_score") > 0) {
        status = lex_decode_int(pairs.at("max_score"), 0, 10000, max_score);
        if (status != Status::Ok) return status;
    }
    if (min_score > max_score) return Status::Range;
    string style;
    string state;
    const bool has_style = pairs.count("bg_style") > 0;
    const bool has_state = pairs.count("state") > 0;
    if (has_style) {
        status = lex_decode_enum(pairs.at("bg_style"),
                                 {"color", "blur", "gradient"}, style);
        if (status != Status::Ok) return status;
    }
    if (has_state) {
        status = lex_decode_enum(pairs.at("state"), {"ready", "edited"}, state);
        if (status != Status::Ok) return status;
    }
    string sort_key = "id";
    string order = "asc";
    if (pairs.count("sort") > 0) {
        status = lex_decode_enum(pairs.at("sort"), {"score", "id", "mask_px"},
                                 sort_key);
        if (status != Status::Ok) return status;
    }
    if (pairs.count("order") > 0) {
        status = lex_decode_enum(pairs.at("order"), {"asc", "desc"}, order);
        if (status != Status::Ok) return status;
    }
    i64 limit = 100;
    if (pairs.count("limit") > 0) {
        status = lex_decode_int(pairs.at("limit"), 0, 100, limit);
        if (status != Status::Ok) return status;
    }
    rows.clear();
    for (const Photo &photo : photos) {
        if (has_style && photo.bg_style != style) continue;
        if (has_state && photo.state != state) continue;
        if (photo.score < min_score || photo.score > max_score) continue;
        rows.push_back(photo);
    }
    match_count = rows.size();
    const bool descending = order == "desc";
    sort(rows.begin(), rows.end(), [&](const Photo &left, const Photo &right) {
        if (sort_key == "id") {
            if (left.photo_id == right.photo_id) return false;
            return descending ? left.photo_id > right.photo_id
                              : left.photo_id < right.photo_id;
        }
        const i64 left_value = sort_key == "score" ? left.score : left.mask_px;
        const i64 right_value = sort_key == "score" ? right.score
                                                    : right.mask_px;
        if (left_value != right_value) {
            return descending ? left_value > right_value
                              : left_value < right_value;
        }
        return left.photo_id < right.photo_id;
    });
    if (static_cast<size_t>(limit) < rows.size()) {
        rows.resize(static_cast<size_t>(limit));
    }
    return Status::Ok;
}

string srch_row_line(const Photo &photo) {
    return "ROW id=" + photo.photo_id + " state=" + photo.state +
           " bg_style=" + photo.bg_style + " score=" + to_string(photo.score) +
           " mask_px=" + to_string(photo.mask_px);
}

}  // namespace engine
