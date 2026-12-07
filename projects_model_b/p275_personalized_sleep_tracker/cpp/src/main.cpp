#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    Engine engine;
    engine.journal.capture(engine.registry);
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (char ch : line) if (!isspace(static_cast<unsigned char>(ch))) blank = false;
        if (blank) continue;
        try {
            const Parsed parsed = lexParse(line);
            const string &command = parsed.command;
            if (command == "EXIT" || command == "QUIT") {
                if (!parsed.pairs.empty()) throw ProtoError("ERR SYNTAX");
                break;
            }
            vector<string> lines;
            if (command == "REGISTER") lines = opsRegister(engine, parsed);
            else if (command == "LOG") lines = opsLog(engine, parsed);
            else if (command == "UPDATE") lines = opsUpdate(engine, parsed);
            else if (command == "REMOVE") lines = opsRemove(engine, parsed);
            else if (command == "ROLLBACK") lines = opsRollback(engine, parsed);
            else if (command == "QUERY") lines = srchQuery(engine.registry, parsed);
            else if (command == "REPORT") lines = metReport(engine.registry, parsed);
            else throw ProtoError("ERR UNKNOWN");
            for (const string &output : lines) cout << output << '\n';
        } catch (const ProtoError &error) {
            cout << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
