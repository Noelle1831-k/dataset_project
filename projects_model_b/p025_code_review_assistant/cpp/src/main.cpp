#include "common.hpp"
using namespace std;
using namespace engine;

static void render_report(OperationEngine &engine, const Args &args) {
    lex_only(args, {"mode", "top", "issue"});
    string mode = lex_required(args, "mode");
    if (mode == "summary") {
        if (lex_has(args, "top") || lex_has(args, "issue")) throw EngineError("ARG");
        cout << met_render(met_summary(engine.registry, engine.journal.revision)) << '\n';
    } else if (mode == "leaderboard") {
        if (lex_has(args, "issue")) throw EngineError("ARG");
        i64 top = lex_int(lex_optional(args, "top", "5"), 1, 100);
        vector<RankRow> rows = srch_rank(engine.registry, top);
        for (size_t i = 0; i < rows.size(); ++i) {
            cout << "RANK " << (i + 1) << " file=" << rows[i].file_id << " open=" << rows[i].open
                 << " risk=" << rows[i].risk << '\n';
        }
        cout << "END RANKS=" << rows.size() << '\n';
    } else if (mode == "inspect") {
        if (lex_has(args, "top")) throw EngineError("ARG");
        cout << met_inspect(reg_issue(engine.registry, lex_required(args, "issue"))) << '\n';
    } else {
        throw EngineError("ARG");
    }
}

static void dispatch(OperationEngine &engine, const Args &args) {
    vector<string> lines;
    if (args.command == "REGISTER") lines = engine.register_file(args);
    else if (args.command == "RAISE") lines = engine.raise_issue(args);
    else if (args.command == "AMEND") lines = engine.amend(args);
    else if (args.command == "REMOVE") lines = engine.remove(args);
    else if (args.command == "ROLLBACK") lines = engine.rollback(args);
    else if (args.command == "FILTER") {
        vector<IssueRec> found = srch_filter(engine.registry, args);
        for (const IssueRec &record : found) {
            cout << "FIND issue=" << record.id << " file=" << record.file_id << " rule=" << record.rule
                 << " severity=" << record.severity << " line=" << record.line << '\n';
        }
        cout << "END FIND count=" << found.size() << '\n';
        return;
    } else if (args.command == "REPORT") {
        render_report(engine, args);
        return;
    } else {
        cout << "ERR COMMAND\n";
        return;
    }
    for (const string &line : lines) cout << line << '\n';
}

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        if (!raw.empty() && raw.back() == '\r') raw.pop_back();
        if (raw.find_first_not_of(" \t") == string::npos) continue;
        try {
            Args args = lex_parse(raw);
            if (args.command.empty()) continue;
            if (args.command == "EXIT" || args.command == "QUIT") {
                if (!args.values.empty()) { cout << "ERR ARG\n"; continue; }
                break;
            }
            dispatch(engine, args);
        } catch (const EngineError &error) {
            cout << "ERR " << error.what() << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
