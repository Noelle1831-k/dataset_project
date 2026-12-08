#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

struct CommandSpec {
    const char *name;
    vector<string> keys;
    Status (Engine::*handler)(const Fields &, string &);
};

const vector<CommandSpec> &commandTable() {
    static const vector<CommandSpec> table = {
        {"DEFINE", {"id", "type", "angle"}, &Engine::define},
        {"STOP", {"id", "at", "color", "alpha"}, &Engine::stop},
        {"UPDATE", {"id", "type", "angle", "opacity"}, &Engine::update},
        {"REMOVE", {"id"}, &Engine::remove},
        {"SAMPLE", {"id", "at"}, &Engine::sample},
        {"ROLLBACK", {"n"}, &Engine::rollback},
    };
    return table;
}

const CommandSpec *findCommand(const string &keyword) {
    for (const CommandSpec &spec : commandTable()) {
        if (keyword == spec.name) {
            return &spec;
        }
    }
    return nullptr;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal(registry);
    Engine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        string keyword;
        vector<string> tokens;
        splitLine(line, keyword, tokens);
        if (keyword.empty()) {
            continue;
        }
        if (keyword == "EXIT" || keyword == "QUIT") {
            break;
        }
        string out;
        Status status = Status::Ok;
        if (keyword == "FILTER") {
            Fields fields;
            status = parseFields(tokens, filterKeys(), fields);
            Query query;
            if (status == Status::Ok) {
                status = parseQuery(fields, query);
            }
            if (status == Status::Ok) {
                vector<Gradient> rows = applyFilter(registry, query);
                out = query.mode == "stats" ? renderStats(rows) : renderRows(rows);
            }
        } else {
            const CommandSpec *spec = findCommand(keyword);
            if (spec == nullptr) {
                status = Status::BadCmd;
            } else {
                Fields fields;
                status = parseFields(tokens, spec->keys, fields);
                if (status == Status::Ok) {
                    auto handler = spec->handler;
                    status = (engine.*handler)(fields, out);
                }
            }
        }
        if (status == Status::Ok) {
            cout << out << "\n";
        } else {
            cout << "ERR " << statusCode(status) << "\n";
        }
    }
    return 0;
}
