#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> VERBS = {"CREATE", "TRANSLATE", "REVISE", "LOCK",
                              "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"};

bool is_stop(const string& verb) {
    return verb == "EXIT" || verb == "QUIT";
}

vector<string> handle_report(OperationEngine& engine, const Fields& fields) {
    has_only(fields, {"id"});
    if (fields.has("id")) {
        string pid = parse_word(fields.at("id"));
        Project* project = engine.reg.get(pid);
        if (project == nullptr) throw CommandError{Status::NotFound};
        return {render_project(*project)};
    }
    return {render_totals(engine.reg)};
}

vector<string> dispatch(OperationEngine& engine, const string& verb,
                        const Fields& fields) {
    if (verb == "CREATE") return engine.create(fields);
    if (verb == "TRANSLATE") return engine.translate(fields);
    if (verb == "REVISE") return engine.revise(fields);
    if (verb == "LOCK") return engine.lock(fields);
    if (verb == "ROLLBACK") return engine.rollback(fields);
    if (verb == "FILTER") return filter_projects(engine.reg, fields);
    if (verb == "LEADERBOARD") return leaderboard(engine.reg, fields);
    if (verb == "REPORT") return handle_report(engine, fields);
    throw CommandError{Status::Syntax};
}

string trimmed(const string& raw) {
    size_t start = raw.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = raw.find_last_not_of(" \t\r\n");
    return raw.substr(start, end - start + 1);
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        string line = trimmed(raw);
        if (line.empty()) continue;
        try {
            Line parsed = parse_line(line);
            if (is_stop(parsed.verb)) break;
            bool known = false;
            for (const string& verb : VERBS) {
                if (parsed.verb == verb) known = true;
            }
            if (!known) throw CommandError{Status::Syntax};
            for (const string& out : dispatch(engine, parsed.verb, parsed.fields)) {
                cout << out << "\n";
            }
        } catch (const CommandError& err) {
            cout << "ERR " << code_of(err.status) << "\n";
        } catch (const exception&) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
