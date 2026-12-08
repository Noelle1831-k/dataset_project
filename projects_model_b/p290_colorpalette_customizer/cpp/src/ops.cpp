#include "common.hpp"

namespace engine {
using namespace std;

namespace {

string render_color(const string &operation, const Color &color) {
    ostringstream text;
    text << "OK " << operation << " id=" << color.ident << " hue=" << color.hue
         << " sat=" << color.sat << " light=" << color.light
         << " contrast=" << color.contrast;
    return text.str();
}

bool has_delta(const map<string, string> &args) {
    return args.count("hue_delta") != 0 || args.count("sat_delta") != 0 ||
           args.count("light_delta") != 0 || args.count("contrast_delta") != 0;
}

}  // namespace

string ops_register(Engine &engine, const vector<Token> &tokens) {
    const map<string, string> args =
        lex_args(tokens, {"id", "hue", "sat", "light", "contrast"});
    lex_require(args, {"id", "hue", "sat", "light"});
    const string ident = dom_checked_id(args.at("id"));
    const int hue = static_cast<int>(lex_range(args.at("hue"), 0, 359));
    const int sat = static_cast<int>(lex_range(args.at("sat"), 0, 100));
    const int light = static_cast<int>(lex_range(args.at("light"), 0, 100));
    const string contrast_text = args.count("contrast") != 0 ? args.at("contrast") : "50";
    const int contrast = static_cast<int>(lex_range(contrast_text, 0, 100));
    if (reg_has(engine.registry, ident)) {
        throw Fault{"DUPLICATE"};
    }
    const Color color = dom_make_color(ident, hue, sat, light, contrast);
    jrn_record(engine.journal, reg_snapshot(engine.registry));
    reg_add(engine.registry, color);
    return render_color("REGISTER", color);
}

string ops_adjust(Engine &engine, const vector<Token> &tokens) {
    const map<string, string> args =
        lex_args(tokens, {"id", "hue_delta", "sat_delta", "light_delta", "contrast_delta"});
    lex_require(args, {"id"});
    if (!has_delta(args)) {
        throw Fault{"SYNTAX"};
    }
    const string ident = dom_checked_id(args.at("id"));
    const Color current = reg_get(engine.registry, ident);
    const int hue_delta = static_cast<int>(lex_range(
        args.count("hue_delta") != 0 ? args.at("hue_delta") : "0", -359, 359));
    const int sat_delta = static_cast<int>(lex_range(
        args.count("sat_delta") != 0 ? args.at("sat_delta") : "0", -100, 100));
    const int light_delta = static_cast<int>(lex_range(
        args.count("light_delta") != 0 ? args.at("light_delta") : "0", -100, 100));
    const int contrast_delta = static_cast<int>(lex_range(
        args.count("contrast_delta") != 0 ? args.at("contrast_delta") : "0", -100, 100));
    const Color updated =
        dom_adjust_color(current, hue_delta, sat_delta, light_delta, contrast_delta);
    jrn_record(engine.journal, reg_snapshot(engine.registry));
    reg_update(engine.registry, updated);
    return render_color("ADJUST", updated);
}

string ops_remove(Engine &engine, const vector<Token> &tokens) {
    const map<string, string> args = lex_args(tokens, {"id"});
    lex_require(args, {"id"});
    const string ident = dom_checked_id(args.at("id"));
    reg_get(engine.registry, ident);
    jrn_record(engine.journal, reg_snapshot(engine.registry));
    reg_remove(engine.registry, ident);
    return "OK REMOVE id=" + ident + " remaining=" + to_string(reg_count(engine.registry));
}

string ops_rollback(Engine &engine, const vector<Token> &tokens) {
    const map<string, string> args = lex_args(tokens, {"steps"});
    const string text = args.count("steps") != 0 ? args.at("steps") : "1";
    const int steps = static_cast<int>(lex_range(text, 1, 1000));
    const int history = jrn_rollback(engine.journal, engine.registry, steps);
    return "OK ROLLBACK steps=" + to_string(steps) + " history=" +
           to_string(history) + " count=" + to_string(reg_count(engine.registry));
}

}  // namespace engine
