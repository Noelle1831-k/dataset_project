#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> dispatch(const string &command, const Fields &fields,
                               Repository &registry, OperationEngine &engine) {
    if (command == "REGISTER") return {engine.register_snippet(fields)};
    if (command == "UPDATE") return {engine.update_snippet(fields)};
    if (command == "REMOVE") return {engine.remove_snippet(fields)};
    if (command == "ROLLBACK") return {engine.rollback(fields)};
    if (command == "FILTER") {
        const FilterResult result = filter_items(registry.list(), fields);
        vector<string> lines;
        lines.push_back("FILTER total=" + to_string(result.total) + " shown=" + to_string(result.rows.size()));
        for (const Snippet &snippet : result.rows) lines.push_back(format_snippet(snippet));
        return lines;
    }
    if (command == "LEADERBOARD") {
        const RankResult result = leaderboard(registry.list(), fields);
        vector<string> lines;
        lines.push_back("LEADERBOARD total=" + to_string(result.total) + " shown=" + to_string(result.rows.size()));
        for (size_t index = 0; index < result.rows.size(); ++index) {
            lines.push_back(format_rank(index + 1, result.rows[index]));
        }
        return lines;
    }
    if (command == "REPORT") {
        reject_unknown(fields, {"id", "lang"});
        if (fields.has("id") && fields.has("lang")) fail(Status::BadArg);
        if (fields.has("id")) {
            const i64 ident = get_int(fields, "id", 1, MAX_ID);
            const Snippet *snippet = registry.get(ident);
            if (snippet == nullptr) fail(Status::NotFound);
            return {format_snippet(*snippet)};
        }
        vector<Snippet> pool = registry.list();
        optional<string> lang;
        if (fields.has("lang")) {
            lang = validate_lang(fields.at("lang"));
            vector<Snippet> selected;
            for (const Snippet &snippet : pool) {
                if (snippet.lang == lang.value()) selected.push_back(snippet);
            }
            pool.swap(selected);
        }
        return {report_summary(pool, lang)};
    }
    fail(Status::BadCmd);
}

int main() {
    Repository registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        const string line = trim_line(raw);
        if (line.empty()) continue;
        try {
            const ParsedLine parsed = parse_line(line);
            string command = parsed.command;
            transform(command.begin(), command.end(), command.begin(), [](unsigned char ch) {
                return static_cast<char>(toupper(ch));
            });
            if (command == "EXIT" || command == "QUIT") break;
            for (const string &rendered : dispatch(command, parsed.fields, registry, engine)) {
                cout << rendered << '\n';
            }
        } catch (const CliError &error) {
            cout << "ERR " << status_code(error.status) << '\n';
        }
    }
    return 0;
}
