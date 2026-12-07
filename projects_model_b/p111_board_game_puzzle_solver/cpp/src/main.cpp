#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(Engine &engine, const ParsedLine &parsed, bool &stop) {
    const string &command = parsed.command;
    if (command == "QUIT" || command == "EXIT") {
        reject_args(parsed.args);
        stop = true;
        return {};
    }
    if (command == "INIT") {
        return engine.init(parsed.args);
    }
    if (command == "ADD") {
        return engine.add(parsed.args);
    }
    if (command == "PLAY") {
        return engine.play(parsed.args);
    }
    if (command == "UNDO") {
        return engine.undo(parsed.args);
    }
    if (command == "EVAL") {
        return engine.evaluate(parsed.args);
    }
    if (command == "QUERY") {
        return engine.query(parsed.args);
    }
    if (command == "STATS") {
        return engine.stats(parsed.args);
    }
    throw InputError("UNKNOWN_CMD");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    bool stop = false;
    string line;
    while (!stop && getline(cin, line)) {
        try {
            ParsedLine parsed;
            if (!parse_line(line, parsed)) {
                continue;
            }
            const vector<string> lines = dispatch(engine, parsed, stop);
            for (const string &output : lines) {
                cout << output << '\n';
            }
        } catch (const InputError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
