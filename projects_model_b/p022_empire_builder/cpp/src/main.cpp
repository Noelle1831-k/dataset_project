#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> render_report(Registry &registry, const Tokens &tokens) {
    auto mode_it = tokens.find("mode");
    string mode = mode_it == tokens.end() ? "" : mode_it->second;
    if (mode == "state" && lex_allowed(tokens, {"mode"})) {
        return {met_state(registry)};
    }
    if (mode == "stats" && lex_allowed(tokens, {"mode"})) {
        return {met_stats(registry)};
    }
    if (mode == "rank" && lex_allowed(tokens, {"mode", "top"})) {
        if (!registry.active) return {"ERR STATE"};
        i64 top = lex_uint(tokens, "top", 1, 10, 3);
        return met_rank(registry, static_cast<int>(top));
    }
    if (mode == "filter" && lex_allowed(tokens, {"mode", "type", "min_level"})) {
        if (!registry.active) return {"ERR STATE"};
        auto type_it = tokens.find("type");
        string kind = type_it == tokens.end() ? "" : type_it->second;
        if (type_it != tokens.end() && !dom_valid_type(kind)) return {"ERR ARG"};
        i64 minimum = lex_uint(tokens, "min_level", 1, 3, 1);
        const string *kind_ptr = type_it == tokens.end() ? nullptr : &kind;
        return met_filter(registry, kind_ptr, static_cast<int>(minimum));
    }
    return {"ERR ARG"};
}

static vector<string> run_command(OperationEngine &engine, Registry &registry,
                                  const string &command, const Tokens &tokens, bool &stop) {
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    if (command == "INIT") return {engine.init(tokens)};
    if (command == "BUILD") {
        if (!lex_allowed(tokens, {"id", "type"})) return {"ERR ARG"};
        return {engine.build(tokens)};
    }
    if (command == "RECRUIT") {
        if (!lex_allowed(tokens, {"n"})) return {"ERR ARG"};
        return {engine.recruit(tokens)};
    }
    if (command == "RAID") {
        if (!lex_allowed(tokens, {"target", "units"})) return {"ERR ARG"};
        return {engine.raid(tokens)};
    }
    if (command == "STEP") {
        if (!lex_allowed(tokens, {"turns"})) return {"ERR ARG"};
        return {engine.step(tokens)};
    }
    if (command == "ROLLBACK") {
        if (!lex_allowed(tokens, {"n"})) return {"ERR ARG"};
        return {engine.rollback(tokens)};
    }
    if (command == "REPORT") return render_report(registry, tokens);
    return {"ERR UNKNOWN"};
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        ParseResult parsed = lex_parse(line);
        if (parsed.blank) continue;
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << "\n";
            continue;
        }
        bool stop = false;
        vector<string> lines;
        try {
            lines = run_command(engine, registry, parsed.command, parsed.tokens, stop);
        } catch (const LexError &) {
            lines = {"ERR ARG"};
        }
        for (const string &item : lines) cout << item << "\n";
        if (stop) break;
    }
    return 0;
}
