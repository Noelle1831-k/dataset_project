#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Row {
    Note note;
    ScoreInfo info;
};

bool known_filter(const string &key) {
    return key == "color" || key == "priority" || key == "min_words" ||
           key == "max_words" || key == "linked" || key == "title" ||
           key == "sort" || key == "dir" || key == "limit";
}
}  // namespace

map<string, string> engine::parse_filter(const vector<string> &args) {
    map<string, string> options;
    for (const string &token : args) {
        pair<string, string> pair_value = split_pair(token);
        if (!known_filter(pair_value.first) || options.count(pair_value.first)) {
            fail(Status::BadArg, "BAD_FIELD");
        }
        options[pair_value.first] = pair_value.second;
    }
    if (options.count("color") && !is_color(options["color"])) {
        fail(Status::BadArg, "BAD_VALUE");
    }
    if (options.count("priority")) parse_integer(options["priority"], MIN_PRIORITY, MAX_PRIORITY);
    i64 minimum = options.count("min_words") ? parse_integer(options["min_words"], 0, MAX_WORDS) : 0;
    i64 maximum = options.count("max_words") ? parse_integer(options["max_words"], 0, MAX_WORDS) : MAX_WORDS;
    if (minimum > maximum) fail(Status::BadArg, "ARG");
    if (options.count("linked")) parse_integer(options["linked"], 0, 1);
    if (options.count("title")) parse_text(options["title"]);
    if (options.count("sort") && !is_sort_field(options["sort"])) {
        fail(Status::BadArg, "BAD_VALUE");
    }
    if (options.count("dir") && options["dir"] != "asc" && options["dir"] != "desc") {
        fail(Status::BadArg, "BAD_VALUE");
    }
    if (options.count("limit")) parse_integer(options["limit"], 1, 100);
    return options;
}

bool engine::matches(const Registry &registry, const Note &note,
                     const map<string, string> &options) {
    if (options.count("color") && note.color != options.at("color")) return false;
    if (options.count("priority") &&
        note.priority != static_cast<int>(parse_integer(options.at("priority")))) return false;
    if (options.count("min_words") &&
        note.words < static_cast<int>(parse_integer(options.at("min_words")))) return false;
    if (options.count("max_words") &&
        note.words > static_cast<int>(parse_integer(options.at("max_words")))) return false;
    if (options.count("title") && note.title != options.at("title")) return false;
    if (options.count("linked")) {
        bool linked = registry.linked(note.ident);
        if ((options.at("linked") == "1") != linked) return false;
    }
    return true;
}

vector<string> engine::filter_notes(const Registry &registry, const vector<string> &args) {
    map<string, string> options = parse_filter(args);
    vector<Row> rows;
    for (const Note &note : registry.active_notes()) {
        if (!matches(registry, note, options)) continue;
        Row row;
        row.note = note;
        row.info = score_for(registry, note);
        rows.push_back(row);
    }
    string field = options.count("sort") ? options.at("sort") : "score";
    bool descending = (options.count("dir") ? options.at("dir") : "desc") == "desc";
    auto id_order = [](const Row &left, const Row &right) { return left.note.ident < right.note.ident; };
    stable_sort(rows.begin(), rows.end(), id_order);
    stable_sort(rows.begin(), rows.end(), [&field, descending](const Row &left, const Row &right) {
        if (field == "id") return descending ? right.note.ident < left.note.ident : left.note.ident < right.note.ident;
        if (field == "title") return descending ? right.note.title < left.note.title : left.note.title < right.note.title;
        i64 left_value = 0;
        i64 right_value = 0;
        if (field == "words") {
            left_value = left.note.words;
            right_value = right.note.words;
        } else if (field == "priority") {
            left_value = left.note.priority;
            right_value = right.note.priority;
        } else if (field == "score") {
            left_value = left.info.score;
            right_value = right.info.score;
        } else if (field == "out") {
            left_value = left.info.outgoing;
            right_value = right.info.outgoing;
        } else {
            left_value = left.info.incoming;
            right_value = right.info.incoming;
        }
        return descending ? right_value < left_value : left_value < right_value;
    });
    vector<Note> matched;
    for (const Row &row : rows) matched.push_back(row.note);
    Summary summary = summarize(matched);
    vector<string> output;
    output.push_back("RESULT count=" + to_string(summary.count) +
                     " avg_words=" + to_string(summary.average) +
                     " median_words=" + to_string(summary.median) +
                     " p90_words=" + to_string(summary.p90));
    size_t maximum = options.count("limit") ? static_cast<size_t>(parse_integer(options["limit"])) : 100;
    for (size_t index = 0; index < rows.size() && index < maximum; index += 1) {
        output.push_back(note_row(registry, rows[index].note));
    }
    return output;
}
