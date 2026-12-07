#include "common.hpp"

using namespace std;
using namespace engine;

struct RouterResult {
    bool stop;
    vector<string> lines;
};

static Outcome inspect(const Registry &registry,
                       const map<string, string> &args) {
    string error = require_keys(args, {"id"});
    if (!error.empty()) {
        return {error, {}};
    }
    string pid;
    if (!parse_word(args.at("id"), 32, pid)) {
        return {"BAD_ID", {}};
    }
    const Project *project = registry.get(pid);
    if (project == nullptr) {
        return {"NOT_FOUND", {}};
    }
    return {"", {render_project(*project)}};
}

static RouterResult dispatch(Registry &registry, JournalLog &journal,
                             const string &verb,
                             const map<string, string> &args) {
    if (verb == "EXIT" || verb == "QUIT") {
        return {true, {}};
    }
    Outcome outcome;
    if (verb == "REGISTER") {
        outcome = apply_register(registry, journal, args);
    } else if (verb == "UPDATE") {
        outcome = apply_update(registry, journal, args);
    } else if (verb == "REMOVE") {
        outcome = apply_remove(registry, journal, args);
    } else if (verb == "ROLLBACK") {
        outcome = apply_rollback(registry, journal, args);
    } else if (verb == "FILTER") {
        outcome = apply_filter(registry, args);
    } else if (verb == "REPORT") {
        outcome = {"", build_report(registry)};
    } else if (verb == "INSPECT") {
        outcome = inspect(registry, args);
    } else {
        outcome = {"UNKNOWN_CMD", {}};
    }
    if (!outcome.ok()) {
        return {false, {"ERR " + outcome.error}};
    }
    return {false, outcome.lines};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    JournalLog journal;
    string raw;
    while (getline(cin, raw)) {
        Parsed parsed = lex_line(raw);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << "\n";
            continue;
        }
        RouterResult result = dispatch(registry, journal, parsed.verb, parsed.args);
        for (const string &line : result.lines) {
            cout << line << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
