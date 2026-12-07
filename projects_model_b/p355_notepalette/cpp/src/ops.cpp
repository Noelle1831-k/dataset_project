#include "common.hpp"

namespace engine {
using namespace std;

namespace {
Result good(const string& text) {
    return Result{true, text};
}

Result bad(const string& code) {
    return Result{false, code};
}
}

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Result OperationEngine::create(const Options& opts) {
    string pid, name, category, layout;
    try {
        check_keys(opts, {"id", "name", "category", "layout"});
        pid = parse_word(opts.at("id"), 12);
        name = parse_word(opts.at("name"), 16);
        category = parse_enum(opts.at("category"), categories());
        layout = parse_enum(opts.at("layout"), layouts());
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    if (registry_.has(pid)) return bad("DUP_ID");
    registry_.add(make_palette(pid, name, category, layout));
    journal_.attach(pid);
    return good("OK CREATE " + pid);
}

Result OperationEngine::add(const Options& opts) {
    string pid, token, role, note;
    try {
        check_keys(opts, {"id", "hex", "role"}, {"note"});
        pid = parse_word(opts.at("id"), 12);
        token = parse_hex(opts.at("hex"));
        role = parse_enum(opts.at("role"), roles());
        note = parse_word(opts.count("note") ? opts.at("note") : "-", 20);
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    Palette* palette = registry_.get(pid);
    if (palette == nullptr) return bad("NOT_FOUND");
    if (palette->colors.size() >= 32) return bad("LIMIT");
    palette->colors.push_back(make_color(token, role, note));
    journal_.record(pid, palette->colors);
    return good("OK ADD " + pid + " " + to_string(palette->colors.size()) + " " + token);
}

Result OperationEngine::update(const Options& opts) {
    string pid, field, value;
    i64 idx = 0;
    try {
        check_keys(opts, {"id", "idx", "field", "value"});
        pid = parse_word(opts.at("id"), 12);
        idx = parse_uint(opts.at("idx"), 1, 32);
        field = parse_enum(opts.at("field"), {"hex", "role", "note"});
        value = opts.at("value");
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    Palette* palette = registry_.get(pid);
    if (palette == nullptr) return bad("NOT_FOUND");
    if (idx > static_cast<i64>(palette->colors.size())) return bad("RANGE");
    Color next = palette->colors[static_cast<size_t>(idx - 1)];
    try {
        if (field == "hex") {
            next = make_color(parse_hex(value), next.role, next.note);
        } else if (field == "role") {
            next.role = parse_enum(value, roles());
        } else {
            next.note = parse_word(value, 20);
        }
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    palette->colors[static_cast<size_t>(idx - 1)] = next;
    journal_.record(pid, palette->colors);
    return good("OK UPDATE " + pid + " " + to_string(idx) + " " + field);
}

Result OperationEngine::remove(const Options& opts) {
    string pid;
    i64 idx = 0;
    try {
        check_keys(opts, {"id", "idx"});
        pid = parse_word(opts.at("id"), 12);
        idx = parse_uint(opts.at("idx"), 1, 32);
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    Palette* palette = registry_.get(pid);
    if (palette == nullptr) return bad("NOT_FOUND");
    if (idx > static_cast<i64>(palette->colors.size())) return bad("RANGE");
    const string token = palette->colors[static_cast<size_t>(idx - 1)].hex;
    palette->colors.erase(palette->colors.begin() + (idx - 1));
    journal_.record(pid, palette->colors);
    return good("OK REMOVE " + pid + " " + to_string(idx) + " " + token);
}

Result OperationEngine::reorder(const Options& opts) {
    string pid;
    i64 source = 0;
    i64 target = 0;
    try {
        check_keys(opts, {"id", "from", "to"});
        pid = parse_word(opts.at("id"), 12);
        source = parse_uint(opts.at("from"), 1, 32);
        target = parse_uint(opts.at("to"), 1, 32);
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    Palette* palette = registry_.get(pid);
    if (palette == nullptr) return bad("NOT_FOUND");
    if (source > static_cast<i64>(palette->colors.size()) ||
        target > static_cast<i64>(palette->colors.size())) {
        return bad("RANGE");
    }
    Color swatch = palette->colors[static_cast<size_t>(source - 1)];
    palette->colors.erase(palette->colors.begin() + (source - 1));
    palette->colors.insert(palette->colors.begin() + (target - 1), swatch);
    journal_.record(pid, palette->colors);
    return good("OK REORDER " + pid + " " + to_string(source) + " " + to_string(target));
}

Result OperationEngine::rollback(const Options& opts) {
    string pid;
    i64 steps = 0;
    try {
        check_keys(opts, {"id", "steps"});
        pid = parse_word(opts.at("id"), 12);
        steps = parse_uint(opts.at("steps"), 1, 1000);
    } catch (const LexError&) {
        return bad("BAD_ARG");
    }
    Palette* palette = registry_.get(pid);
    if (palette == nullptr) return bad("NOT_FOUND");
    vector<Color> state;
    if (!journal_.rollback(pid, steps, state)) return bad("RANGE");
    palette->colors = state;
    return good("OK ROLLBACK " + pid + " " + to_string(steps) + " " +
                to_string(state.size()));
}
}
