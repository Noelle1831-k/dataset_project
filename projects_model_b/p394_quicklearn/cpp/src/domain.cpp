#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

int format_bonus(const string &format) {
    if (format == "summary") return 250;
    if (format == "guide") return 100;
    if (format == "flashcards") return 150;
    throw ProtocolError(Status::BadArg);
}

bool is_mutable(const string &key) {
    return key == "title" || key == "category" || key == "level"
        || key == "minutes" || key == "rating" || key == "format";
}

}  // namespace

optional<string> engine::parse_format(const Fields &fields, bool required) {
    auto found = fields.find("format");
    if (found == fields.end()) {
        if (required) throw ProtocolError(Status::BadArg);
        return nullopt;
    }
    const string &format = found->second;
    if (format != "summary" && format != "guide" && format != "flashcards") {
        throw ProtocolError(Status::BadArg);
    }
    return format;
}

Entry engine::make_entry(const Fields &fields) {
    Entry entry;
    entry.id = *parse_name(fields, "id", 24, true);
    entry.title = *parse_name(fields, "title", 40, true);
    entry.category = *parse_name(fields, "category", 20, true);
    entry.level = *parse_integer(fields, "level", 1, 5, true);
    entry.minutes = *parse_integer(fields, "minutes", 1, 600, true);
    entry.rating = *parse_integer(fields, "rating", 0, 10000, true);
    entry.format = *parse_format(fields, true);
    return entry;
}

Entry engine::merge_entry(const Entry &entry, const Fields &fields) {
    bool touched = false;
    for (const auto &pair : fields) {
        if (is_mutable(pair.first)) touched = true;
    }
    if (!touched) throw ProtocolError(Status::BadArg);
    Entry merged = entry;
    auto title = parse_name(fields, "title", 40);
    auto category = parse_name(fields, "category", 20);
    auto level = parse_integer(fields, "level", 1, 5);
    auto minutes = parse_integer(fields, "minutes", 1, 600);
    auto rating = parse_integer(fields, "rating", 0, 10000);
    auto format = parse_format(fields);
    if (title) merged.title = *title;
    if (category) merged.category = *category;
    if (level) merged.level = *level;
    if (minutes) merged.minutes = *minutes;
    if (rating) merged.rating = *rating;
    if (format) merged.format = *format;
    return merged;
}

i64 engine::quick_score(const Entry &entry) {
    const i64 raw = static_cast<i64>(entry.rating) * 3
        + static_cast<i64>(entry.level) * 1000
        + static_cast<i64>(600 - entry.minutes) * 10
        + format_bonus(entry.format);
    return raw / 2;
}

int engine::compare_entries(const Entry &left, const Entry &right) {
    const i64 left_score = quick_score(left);
    const i64 right_score = quick_score(right);
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    if (left.rating != right.rating) return left.rating > right.rating ? -1 : 1;
    if (left.minutes != right.minutes) return left.minutes < right.minutes ? -1 : 1;
    if (left.level != right.level) return left.level > right.level ? -1 : 1;
    if (left.id != right.id) return left.id < right.id ? -1 : 1;
    return 0;
}

string engine::render_item(const Entry &entry) {
    return "ITEM id=" + entry.id + " score=" + to_string(quick_score(entry))
        + " title=" + entry.title + " category=" + entry.category
        + " level=" + to_string(entry.level) + " minutes=" + to_string(entry.minutes)
        + " rating=" + to_string(entry.rating) + " format=" + entry.format;
}
