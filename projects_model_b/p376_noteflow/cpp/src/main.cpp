#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::dispatch(Operations &engine, const string &raw) {
    vector<string> parts = tokenize(raw);
    if (parts.empty()) return {};
    string command = parts[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    vector<string> args(parts.begin() + 1, parts.end());
    if (command == "EXIT" || command == "QUIT") return {"__STOP__"};
    if (command == "CREATE") return {engine.create(args)};
    if (command == "UPDATE") return {engine.update(args)};
    if (command == "REMOVE") return {engine.remove(args)};
    if (command == "LINK") return {engine.link(args)};
    if (command == "ROLLBACK") return {engine.rollback(args)};
    if (command == "FILTER") return filter_notes(engine.registry, args);
    if (command == "INSPECT") {
        if (args.size() != 1) fail(Status::BadArg, "MISSING_ARGS");
        return {inspect_note(engine.registry, parse_id(args[0]))};
    }
    fail(Status::BadArg, "UNKNOWN_COMMAND");
}

int main() {
    Operations engine_instance;
    string raw;
    while (getline(cin, raw)) {
        try {
            vector<string> lines = dispatch(engine_instance, raw);
            if (!lines.empty() && lines[0] == "__STOP__") return 0;
            for (const string &line : lines) cout << line << '\n';
        } catch (const CommandError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
