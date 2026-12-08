#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::rollback(Registry& registry, JournalLog& log,
                                const map<string, string>& values) {
    rejectUnknown(values, {"steps"});
    int steps = parseInteger(values, "steps", 1, 1000, true);
    if (!log.canRollback(steps)) {
        fail(Status::Rollback, "not enough journal entries");
    }
    int revision = registry.revision();
    for (int count = 0; count < steps; ++count) {
        JournalEntry entry = log.pop();
        if (entry.kind == "create") {
            registry.removeAny(entry.rid);
        } else {
            registry.put(entry.before);
        }
        revision = entry.revisionBefore;
    }
    registry.setRevision(revision);
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " rev=" + to_string(revision)};
}

bool engine::dispatch(const string& line, Registry& registry, JournalLog& log,
                      OperationEngine& operation, vector<string>& output) {
    ParsedLine parsed = tokenize(line);
    const string& verb = parsed.verb;
    const map<string, string>& values = parsed.values;
    if (verb == "EXIT" || verb == "QUIT") {
        if (!values.empty()) {
            fail(Status::Syntax, "exit takes no arguments");
        }
        return false;
    }
    if (verb == "CREATE") {
        output = operation.create(values);
    } else if (verb == "UPDATE") {
        output = operation.update(values);
    } else if (verb == "REMOVE") {
        output = operation.remove(values);
    } else if (verb == "GENERATE") {
        output = operation.generate(values);
    } else if (verb == "FILTER") {
        output = renderFilter(filterRecipes(registry, values));
    } else if (verb == "RANK") {
        rejectUnknown(values, {"limit"});
        int limit = parseInteger(values, "limit", 1, 20, true);
        output = renderRank(rankRecipes(registry, limit), static_cast<int>(registry.size()));
    } else if (verb == "ROLLBACK") {
        output = rollback(registry, log, values);
    } else {
        fail(Status::Command, "unknown command " + verb);
    }
    return true;
}

int main() {
    Registry registry;
    JournalLog log;
    OperationEngine operation(registry, log);
    string raw;
    while (getline(cin, raw)) {
        size_t first = raw.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }
        size_t last = raw.find_last_not_of(" \t\r\n");
        string line = raw.substr(first, last - first + 1);
        vector<string> output;
        try {
            if (!dispatch(line, registry, log, operation, output)) {
                break;
            }
            for (const string& text : output) {
                cout << text << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR E_STATE\n";
        }
    }
    return 0;
}
