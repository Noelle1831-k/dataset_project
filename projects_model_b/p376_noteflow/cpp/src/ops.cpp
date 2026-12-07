#include "common.hpp"
using namespace std;
using namespace engine;

map<string, string> engine::parse_options(const vector<string> &tokens,
                                          const vector<string> &allowed,
                                          const vector<string> &required) {
    map<string, string> values;
    for (const string &token : tokens) {
        pair<string, string> pair_value = split_pair(token);
        bool known = false;
        for (const string &key : allowed) {
            if (key == pair_value.first) known = true;
        }
        if (!known || values.find(pair_value.first) != values.end()) {
            fail(Status::BadArg, "BAD_FIELD");
        }
        values[pair_value.first] = pair_value.second;
    }
    for (const string &key : required) {
        if (values.find(key) == values.end()) fail(Status::BadArg, "MISSING_ARGS");
    }
    return values;
}

void Operations::commit() {
    journal.record(registry);
    sequence += 1;
}

string Operations::create(const vector<string> &args) {
    if (args.size() < 5) fail(Status::BadArg, "MISSING_ARGS");
    string ident = parse_id(args[0]);
    vector<string> option_tokens(args.begin() + 1, args.end());
    map<string, string> fields = parse_options(option_tokens, {"title", "color", "priority", "words"},
        {"title", "color", "priority", "words"});
    string title = parse_text(fields["title"]);
    if (!is_color(fields["color"])) fail(Status::BadArg, "BAD_VALUE");
    i64 priority_value = parse_integer(fields["priority"], MIN_PRIORITY, MAX_PRIORITY);
    i64 words_value = parse_integer(fields["words"], 0, MAX_WORDS);
    if (registry.get_any(ident) != nullptr) fail(Status::BadArg, "EXISTS");
    int priority = static_cast<int>(priority_value);
    int words = static_cast<int>(words_value);
    Note note = make_note(ident, title, fields["color"], priority, words, sequence);
    commit();
    registry.add(note);
    return "OK CREATE " + ident;
}

string Operations::update(const vector<string> &args) {
    if (args.size() < 2) fail(Status::BadArg, "MISSING_ARGS");
    string ident = parse_id(args[0]);
    vector<string> option_tokens(args.begin() + 1, args.end());
    map<string, string> fields = parse_options(option_tokens, {"title", "color", "priority", "words"});
    Note *note = registry.get_active(ident);
    if (note == nullptr) fail(Status::NotFound, "NOT_FOUND");
    if (fields.empty()) fail(Status::BadArg, "MISSING_ARGS");
    string title = note->title;
    string color = note->color;
    int priority = note->priority;
    int words = note->words;
    if (fields.count("title")) title = parse_text(fields["title"]);
    if (fields.count("color")) {
        color = fields["color"];
        if (!is_color(color)) fail(Status::BadArg, "BAD_VALUE");
    }
    if (fields.count("priority")) {
        priority = static_cast<int>(parse_integer(fields["priority"], MIN_PRIORITY, MAX_PRIORITY));
    }
    if (fields.count("words")) {
        words = static_cast<int>(parse_integer(fields["words"], 0, MAX_WORDS));
    }
    commit();
    note->title = title;
    note->color = color;
    note->priority = priority;
    note->words = words;
    return "OK UPDATE " + ident;
}

string Operations::remove(const vector<string> &args) {
    if (args.size() != 1) fail(Status::BadArg, "MISSING_ARGS");
    string ident = parse_id(args[0]);
    Note *note = registry.get_active(ident);
    if (note == nullptr) fail(Status::NotFound, "NOT_FOUND");
    commit();
    note->active = false;
    return "OK REMOVE " + ident;
}

string Operations::link(const vector<string> &args) {
    if (args.size() != 2) fail(Status::BadArg, "MISSING_ARGS");
    string source = parse_id(args[0]);
    string target = parse_id(args[1]);
    if (source == target) fail(Status::BadArg, "SELF_LINK");
    if (registry.get_active(source) == nullptr || registry.get_active(target) == nullptr) {
        fail(Status::NotFound, "NOT_FOUND");
    }
    if (registry.has_link(source, target)) fail(Status::BadArg, "LINK_EXISTS");
    commit();
    registry.add_link(source, target);
    return "OK LINK " + source + " " + target;
}

string Operations::rollback(const vector<string> &args) {
    if (args.size() != 1) fail(Status::BadArg, "MISSING_ARGS");
    i64 count_value = parse_integer(args[0], 0, 1000000);
    int count = static_cast<int>(count_value);
    optional<Registry> restored = journal.rollback(count);
    if (restored.has_value()) registry = restored.value();
    return "OK ROLLBACK " + to_string(count);
}
