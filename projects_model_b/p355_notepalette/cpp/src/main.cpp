#include "common.hpp"

namespace engine {
using namespace std;

namespace {
string trim_line(const string& raw) {
    const size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}

Lines handle_report(Registry& registry, const Options& opts) {
    try {
        const string mode = opts.count("mode") ? opts.at("mode") : "";
        if (mode == "detail") {
            check_keys(opts, {"mode", "id"});
            const string pid = parse_word(opts.at("id"), 12);
            const Palette* palette = registry.get(pid);
            if (palette == nullptr) return {"ERR NOT_FOUND"};
            return render_detail(*palette, palette_stats(*palette), sort_colors(palette->colors));
        }
        if (mode == "filter") {
            check_keys(opts, {"mode"}, {"category", "sort", "limit"});
            const string category = opts.count("category") ? opts.at("category") : "all";
            if (category != "all" && parse_enum(category, categories()) != category) {
                return {"ERR BAD_ARG"};
            }
            const string sort_key = opts.count("sort") ? opts.at("sort") : "name";
            if (sort_key != "name" && sort_key != "count" &&
                sort_key != "balance" && sort_key != "contrast") {
                return {"ERR BAD_ARG"};
            }
            const i64 limit = parse_uint(opts.count("limit") ? opts.at("limit") : "5", 1, 20);
            auto filtered = filter_palettes(registry, category, sort_key, limit);
            return render_filter(category, sort_key, filtered.first, filtered.second);
        }
        if (mode == "rank") {
            check_keys(opts, {"mode"}, {"metric", "limit"});
            const string metric = opts.count("metric") ? opts.at("metric") : "count";
            if (metric != "count" && metric != "contrast" && metric != "balance") {
                return {"ERR BAD_ARG"};
            }
            const i64 limit = parse_uint(opts.count("limit") ? opts.at("limit") : "5", 1, 20);
            auto ranked = rank_palettes(registry, metric, limit);
            return render_rank(metric, ranked.first, ranked.second);
        }
        return {"ERR BAD_ARG"};
    } catch (const LexError&) {
        return {"ERR BAD_ARG"};
    }
}

Lines dispatch(OperationEngine& engine, Registry& registry, const string& verb, const Options& opts) {
    if (verb == "REPORT") return handle_report(registry, opts);
    Result result;
    if (verb == "CREATE") result = engine.create(opts);
    else if (verb == "ADD") result = engine.add(opts);
    else if (verb == "UPDATE") result = engine.update(opts);
    else if (verb == "REMOVE") result = engine.remove(opts);
    else if (verb == "REORDER") result = engine.reorder(opts);
    else if (verb == "ROLLBACK") result = engine.rollback(opts);
    else return {"ERR UNKNOWN_CMD"};
    return {result.ok ? result.text : "ERR " + result.text};
}
}

}

using namespace std;
using namespace engine;

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        const string line = trim_line(raw);
        if (line.empty() || line[0] == '#') continue;
        string verb;
        Options opts;
        try {
            if (!tokenize_line(line, verb, opts)) continue;
        } catch (const LexError&) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (verb == "EXIT" || verb == "QUIT") break;
        Lines output = dispatch(engine, registry, verb, opts);
        for (const string& text : output) cout << text << "\n";
    }
    return 0;
}
