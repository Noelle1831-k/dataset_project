#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    BattleEngine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            lex::Parsed parsed = lex::parseLine(raw);
            if (parsed.blank) continue;
            const string &command = parsed.command;
            if (command == "EXIT" || command == "QUIT") {
                if (!parsed.args.empty()) throw ProtocolError("SYNTAX");
                break;
            }
            string output;
            if (command == "INIT") {
                output = engine.initMatch(parsed.args);
            } else if (command == "REGISTER") {
                output = engine.registerPlayer(parsed.args);
            } else if (command == "ACT") {
                output = engine.act(parsed.args);
            } else if (command == "ZONE") {
                output = engine.zone(parsed.args);
            } else if (command == "ROLLBACK") {
                output = engine.rollback(parsed.args);
            } else if (command == "QUERY") {
                output = engine.query(parsed.args);
            } else {
                throw ProtocolError("SYNTAX");
            }
            if (!output.empty()) cout << output << "\n";
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code() << "\n";
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
