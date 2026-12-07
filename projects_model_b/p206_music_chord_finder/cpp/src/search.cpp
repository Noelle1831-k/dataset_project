#include "common.hpp"

namespace engine {
namespace {

const std::vector<std::string> FILTER_KEYS{
    "chord", "quality", "min_beats", "max_beats", "min_velocity",
    "max_velocity", "sort", "dir", "limit"};
const std::vector<std::string> SORT_KEYS{"id", "chord", "beats", "velocity"};

bool known_sort(const std::string &value) {
    return std::find(SORT_KEYS.begin(), SORT_KEYS.end(), value) != SORT_KEYS.end();
}

bool read_range(const Args &args, const std::string &low_key,
                const std::string &high_key, i64 &low, i64 &high) {
    low = 0;
    high = 9999;
    const auto low_it = args.find(low_key);
    if (low_it != args.end() && !lex_parse_int(low_it->second, 0, 9999, low)) {
        return false;
    }
    const auto high_it = args.find(high_key);
    if (high_it != args.end() && !lex_parse_int(high_it->second, 0, 9999, high)) {
        return false;
    }
    return low <= high;
}

i64 primary_compare(const Event &left, const Event &right, const std::string &key) {
    if (key == "id") {
        return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
    }
    if (key == "beats") {
        return left.beats < right.beats ? -1 : (left.beats > right.beats ? 1 : 0);
    }
    if (key == "velocity") {
        return left.velocity < right.velocity ? -1
            : (left.velocity > right.velocity ? 1 : 0);
    }
    return left.chord < right.chord ? -1 : (left.chord > right.chord ? 1 : 0);
}

}  // namespace

Result srch_filter(const std::vector<Event> &events, const Args &args) {
    for (const auto &pair : args) {
        if (std::find(FILTER_KEYS.begin(), FILTER_KEYS.end(), pair.first)
            == FILTER_KEYS.end()) {
            return fail(Status::BadArg);
        }
    }
    const std::string sort_key = args.count("sort") == 0 ? "id" : args.at("sort");
    const std::string direction = args.count("dir") == 0 ? "asc" : args.at("dir");
    if (!known_sort(sort_key) || (direction != "asc" && direction != "desc")) {
        return fail(Status::BadArg);
    }
    i64 limit = 20;
    if (args.count("limit") != 0 && !lex_parse_int(args.at("limit"), 1, 50, limit)) {
        return fail(Status::BadArg);
    }
    static const std::vector<std::string> TOKEN_KEYS{"chord", "quality"};
    for (const std::string &key : TOKEN_KEYS) {
        const auto found = args.find(key);
        std::string ignored;
        if (found != args.end() && !dom_token(key, found->second, ignored)) {
            return fail(Status::BadArg);
        }
    }
    i64 low_beats = 0;
    i64 high_beats = 0;
    i64 low_velocity = 0;
    i64 high_velocity = 0;
    if (!read_range(args, "min_beats", "max_beats", low_beats, high_beats)
        || !read_range(args, "min_velocity", "max_velocity", low_velocity, high_velocity)) {
        return fail(Status::BadArg);
    }
    std::vector<Event> rows;
    for (const Event &event : events) {
        const auto chord_it = args.find("chord");
        const auto quality_it = args.find("quality");
        if (chord_it != args.end() && event.chord != chord_it->second) {
            continue;
        }
        if (quality_it != args.end() && event.quality != quality_it->second) {
            continue;
        }
        if (event.beats < low_beats || event.beats > high_beats) {
            continue;
        }
        if (event.velocity < low_velocity || event.velocity > high_velocity) {
            continue;
        }
        rows.push_back(event);
    }
    std::sort(rows.begin(), rows.end(), [&](const Event &left, const Event &right) {
        const i64 cmp = primary_compare(left, right, sort_key);
        if (cmp != 0) {
            return direction == "asc" ? cmp < 0 : cmp > 0;
        }
        return left.id < right.id;
    });
    const std::size_t shown = std::min(rows.size(), static_cast<std::size_t>(limit));
    std::vector<std::string> lines;
    lines.push_back("FILTER matched=" + std::to_string(rows.size())
        + " shown=" + std::to_string(shown));
    for (std::size_t index = 0; index < shown; ++index) {
        lines.push_back(dom_render(rows[index]));
    }
    return Result{Status::Ok, lines};
}

}  // namespace engine
