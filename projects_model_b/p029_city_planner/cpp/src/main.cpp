#include "common.hpp"

#include <string>

using namespace std;
using namespace engine;

vector<string> engine::dispatchCommand(OperationEngine &engine, const Registry &registry,
                                       const string &command,
                                       const map<string, string> &fields) {
    if (command == "INIT") return {engine.initialize(fields)};
    if (command == "BUILD") return {engine.build(fields)};
    if (command == "UPGRADE") return {engine.upgrade(fields)};
    if (command == "DEMOLISH") return {engine.demolish(fields)};
    if (command == "STEP") return {engine.step(fields)};
    if (command == "ROLLBACK") return {engine.rollback(fields)};
    if (command == "QUERY") return runQuery(registry, fields);
    throw LexError("COMMAND");
}

int engine::runStream(istream &source) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(source, line)) {
        try {
            ParsedRequest request = parseLine(line);
            if (!request.present) continue;
            if (request.stop) break;
            vector<string> outputs =
                dispatchCommand(engine, registry, request.command, request.fields);
            for (const string &output : outputs) cout << output << '\n';
        } catch (const LexError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

int main() {
    return engine::runStream(cin);
}
