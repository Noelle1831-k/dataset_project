#include "common.hpp"

using namespace std;
using namespace engine;

static const map<string, vector<string>> ALLOWED = {
    {"DEFINE", {"id", "sound", "steps", "velocity"}},
    {"PLACE", {"id", "step", "velocity"}},
    {"REMOVE", {"id", "step"}},
    {"CONFIG", {"bpm", "swing", "quantize"}},
    {"FILTER", {"sound", "min_hits", "max_hits", "order", "top"}},
    {"ROLLBACK", {"count"}},
    {"REPORT", {"id", "mode", "metric", "top"}},
    {"EXIT", {}},
    {"QUIT", {}},
};

static void validate_fields(const string& verb, const Fields& fields) {
    const vector<string>& allowed = ALLOWED.at(verb);
    for (const auto& entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw InputError("BAD_FIELD", "unknown field " + entry.first);
        }
    }
}

static Lines handle_report(OperationEngine& engine, const Fields& fields) {
    const string mode = as_choice_default(fields, "mode", {"summary", "leaderboard"},
                                          "detail");
    if (mode == "detail") {
        const string ident = as_word(fields, "id").value();
        if (fields.find("mode") != fields.end() || fields.find("metric") != fields.end() ||
            fields.find("top") != fields.end()) {
            throw InputError("BAD_FIELD", "detail report takes id only");
        }
        return {render_inspection(engine.repo.get(ident))};
    }
    if (fields.find("id") != fields.end()) {
        throw InputError("BAD_FIELD", "summary/leaderboard report cannot take id");
    }
    if (mode == "summary") return {build_summary(engine.repo, engine.config)};
    const string metric = as_choice(fields, "metric", {"hits", "density", "velocity", "energy"});
    auto top = as_int(fields, "top", 1, 100, false);
    vector<const Pattern*> chosen = select_top(engine.repo.all(), metric,
                                               top ? *top : 100, engine.config);
    return render_leaderboard(chosen, metric, engine.config);
}

static Lines handle_filter(const OperationEngine& engine, const Fields& fields) {
    vector<const Pattern*> selected = filter_patterns(engine.repo, fields, engine.config);
    if (selected.empty()) return {"NONE"};
    Lines lines;
    for (const Pattern* pattern : selected) {
        lines.push_back(render_filter_row(*pattern, engine.config));
    }
    return lines;
}

int run_stream(istream& stream, ostream& sink) {
    Registry repo;
    Config config;
    Journal journal;
    journal.start(repo, config);
    OperationEngine engine(repo, config, journal);
    string raw;
    while (getline(stream, raw)) {
        try {
            auto request = parse_line(raw);
            if (!request) continue;
            validate_fields(request->verb, request->fields);
            if (request->verb == "EXIT" || request->verb == "QUIT") break;
            Lines rendered;
            if (request->verb == "FILTER") {
                rendered = handle_filter(engine, request->fields);
            } else if (request->verb == "REPORT") {
                rendered = handle_report(engine, request->fields);
            } else if (request->verb == "CONFIG") {
                rendered = engine.configure(request->fields);
            } else if (request->verb == "DEFINE") {
                rendered = engine.define(request->fields);
            } else if (request->verb == "PLACE") {
                rendered = engine.place(request->fields);
            } else if (request->verb == "REMOVE") {
                rendered = engine.remove(request->fields);
            } else if (request->verb == "ROLLBACK") {
                rendered = engine.rollback(request->fields);
            }
            for (const string& line : rendered) sink << line << '\n';
        } catch (const InputError& error) {
            sink << "ERR " << error.code << '\n';
        } catch (const exception&) {
            sink << "ERR INTERNAL\n";
        }
    }
    return 0;
}

int main() {
    return run_stream(cin, cout);
}
