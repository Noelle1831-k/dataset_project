#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct CommandResult {
    bool ok;
    vector<string> lines;
    bool stop;
};

struct NumberField {
    bool present = false;
    i64 value = 0;
    string error;
};

struct TextField {
    bool present = false;
    string value;
    string error;
};

struct NotesField {
    bool present = false;
    vector<i64> value;
    string error;
};

string first_error(initializer_list<string> errors) {
    for (const string &error : errors) {
        if (!error.empty()) {
            return error;
        }
    }
    return "";
}

NumberField read_number(const map<string, string> &args, const string &name,
                        i64 low, i64 high, bool required) {
    NumberField field;
    const auto found = args.find(name);
    if (found == args.end()) {
        field.error = required ? "SYNTAX" : "";
        return field;
    }
    field.present = true;
    if (parse_uint(found->second, low, high, field.value) != Status::Ok) {
        field.error = "VALUE";
    }
    return field;
}

TextField read_style(const map<string, string> &args, bool required) {
    TextField field;
    const auto found = args.find("style");
    if (found == args.end()) {
        field.error = required ? "SYNTAX" : "";
        return field;
    }
    field.present = true;
    field.value = normalize_style(found->second);
    if (field.value.empty()) {
        field.error = "VALUE";
    }
    return field;
}

NotesField read_notes(const map<string, string> &args, bool required) {
    NotesField field;
    const auto found = args.find("notes");
    if (found == args.end()) {
        field.error = required ? "SYNTAX" : "";
        return field;
    }
    field.present = true;
    if (parse_notes(found->second, field.value) != Status::Ok) {
        field.error = "VALUE";
    }
    return field;
}

CommandResult fail(const string &code) {
    return {false, {"ERR " + code}, false};
}

CommandResult handle_load(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"id", "key", "style", "level", "notes"});
    if (!arg_error.empty()) {
        return fail(arg_error);
    }
    for (const string &name : {"id", "key", "style", "level", "notes"}) {
        if (args.find(name) == args.end()) {
            return fail("SYNTAX");
        }
    }
    string id;
    string id_error;
    if (parse_id(args.at("id"), id) != Status::Ok) {
        id_error = "VALUE";
    }
    const NumberField key = read_number(args, "key", 0, 11, true);
    const TextField style = read_style(args, true);
    const NumberField level = read_number(args, "level", 0, 100, true);
    const NotesField notes = read_notes(args, true);
    const string error = first_error({id_error, key.error, style.error, level.error, notes.error});
    if (!error.empty()) {
        return fail(error);
    }
    const Outcome outcome = engine.load(id, key.value, style.value, level.value, notes.value);
    return {outcome.ok, outcome.lines, false};
}

CommandResult handle_harmonize(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"id", "style", "level"});
    if (!arg_error.empty() || args.find("id") == args.end()) {
        return fail(arg_error.empty() ? "SYNTAX" : arg_error);
    }
    string id;
    string id_error;
    if (parse_id(args.at("id"), id) != Status::Ok) {
        id_error = "VALUE";
    }
    const NumberField level = read_number(args, "level", 0, 100, false);
    const TextField style = read_style(args, false);
    const string error = first_error({id_error, level.error, style.error});
    if (!error.empty()) {
        return fail(error);
    }
    const Outcome outcome = engine.harmonize(
        id, level.present ? optional<i64>(level.value) : nullopt,
        style.present ? optional<string>(style.value) : nullopt);
    return {outcome.ok, outcome.lines, false};
}

CommandResult handle_update(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"id", "key", "style", "level", "notes"});
    if (!arg_error.empty() || args.find("id") == args.end()) {
        return fail(arg_error.empty() ? "SYNTAX" : arg_error);
    }
    bool has_edit = false;
    for (const string &name : {"key", "style", "level", "notes"}) {
        has_edit = has_edit || args.find(name) != args.end();
    }
    if (!has_edit) {
        return fail("SYNTAX");
    }
    string id;
    string id_error;
    if (parse_id(args.at("id"), id) != Status::Ok) {
        id_error = "VALUE";
    }
    const NumberField key = read_number(args, "key", 0, 11, false);
    const TextField style = read_style(args, false);
    const NumberField level = read_number(args, "level", 0, 100, false);
    const NotesField notes = read_notes(args, false);
    const string error = first_error({id_error, key.error, style.error, level.error, notes.error});
    if (!error.empty()) {
        return fail(error);
    }
    Updates edits;
    if (key.present) {
        edits.key = key.value;
    }
    if (style.present) {
        edits.style = style.value;
    }
    if (level.present) {
        edits.level = level.value;
    }
    if (notes.present) {
        edits.notes = notes.value;
    }
    const Outcome outcome = engine.update(id, edits);
    return {outcome.ok, outcome.lines, false};
}

CommandResult handle_remove(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"id"});
    if (!arg_error.empty() || args.find("id") == args.end()) {
        return fail(arg_error.empty() ? "SYNTAX" : arg_error);
    }
    string id;
    if (parse_id(args.at("id"), id) != Status::Ok) {
        return fail("VALUE");
    }
    const Outcome outcome = engine.remove(id);
    return {outcome.ok, outcome.lines, false};
}

CommandResult handle_rollback(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"version"});
    if (!arg_error.empty() || args.find("version") == args.end()) {
        return fail(arg_error.empty() ? "SYNTAX" : arg_error);
    }
    i64 version = 0;
    if (parse_uint(args.at("version"), 0, kMaxVersion, version) != Status::Ok) {
        return fail("VALUE");
    }
    const Outcome outcome = engine.rollback(version);
    return {outcome.ok, outcome.lines, false};
}

CommandResult handle_filter(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(
        args, {"key", "style", "level_min", "level_max", "sort", "top"});
    if (!arg_error.empty()) {
        return fail(arg_error);
    }
    const NumberField key = read_number(args, "key", 0, 11, false);
    const TextField style = read_style(args, false);
    const NumberField low = read_number(args, "level_min", 0, 100, false);
    const NumberField high = read_number(args, "level_max", 0, 100, false);
    const NumberField top = read_number(args, "top", 0, 100, false);
    const string mode = args.find("sort") == args.end() ? "id" : args.at("sort");
    if (mode != "id" && mode != "score" && mode != "level" && mode != "key") {
        return fail("VALUE");
    }
    const string error = first_error({key.error, style.error, low.error, high.error, top.error});
    if (!error.empty()) {
        return fail(error);
    }
    FilterOptions options;
    options.key = key.present ? optional<i64>(key.value) : nullopt;
    options.style = style.present ? optional<string>(style.value) : nullopt;
    options.level_min = low.present ? low.value : 0;
    options.level_max = high.present ? high.value : 100;
    options.sort_mode = mode;
    options.top = top.present ? optional<i64>(top.value) : nullopt;
    const FilterResult result = filter_tracks(engine.registry, options);
    if (result.status != Status::Ok) {
        return fail("RANGE");
    }
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(result.rows.size()));
    for (const Track *track : result.rows) {
        lines.push_back(track_line(*track));
    }
    return {true, lines, false};
}

CommandResult handle_report(Engine &engine, const map<string, string> &args) {
    const string arg_error = check_args(args, {"id"});
    if (!arg_error.empty()) {
        return fail(arg_error);
    }
    const i64 version = engine.journal.version();
    const auto found = args.find("id");
    if (found == args.end()) {
        return {true, {report_global(engine.registry, version)}, false};
    }
    string id;
    if (parse_id(found->second, id) != Status::Ok) {
        return fail("VALUE");
    }
    const Track *track = engine.registry.get(id);
    if (track == nullptr) {
        return fail("EMPTY");
    }
    return {true, {report_track(*track, version)}, false};
}

CommandResult execute(Engine &engine, const Parsed &parsed) {
    const string &command = parsed.command;
    if (command == "EXIT" || command == "QUIT") {
        return parsed.args.empty() ? CommandResult{true, {}, true}
                                   : CommandResult{false, {"ERR SYNTAX"}, true};
    }
    if (command == "LOAD") return handle_load(engine, parsed.args);
    if (command == "HARMONIZE") return handle_harmonize(engine, parsed.args);
    if (command == "UPDATE") return handle_update(engine, parsed.args);
    if (command == "REMOVE") return handle_remove(engine, parsed.args);
    if (command == "ROLLBACK") return handle_rollback(engine, parsed.args);
    if (command == "FILTER") return handle_filter(engine, parsed.args);
    if (command == "REPORT") return handle_report(engine, parsed.args);
    return fail("UNKNOWN");
}

} // namespace

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        const Parsed parsed = parse_line(line);
        if (parsed.command.empty()) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        CommandResult result = execute(engine, parsed);
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
