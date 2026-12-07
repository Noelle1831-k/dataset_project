#include "common.hpp"
using namespace std;
using namespace engine;
static string executeCommand(const string &command, const Tokens &tokens,
                             Registry &registry, Journal &journal,
                             OperationEngine &engine) {
    if (command == "REGISTER") return engine.registerRoute(tokens);
    if (command == "UPDATE") return engine.updateRoute(tokens);
    if (command == "REMOVE") return engine.removeRoute(tokens);
    if (command == "ROLLBACK") return engine.rollback(tokens);
    if (command == "FILTER") return searchFilter(registry, tokens);
    if (command == "RANK") return searchRank(registry, tokens);
    if (command == "REPORT") {
        lexFields(tokens, {}, {});
        return metricsReport(registry, journal);
    }
    throw Error("ERR_SYNTAX");
}
int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal(registry);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        Tokens tokens = lexTokenize(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (command == "EXIT" || command == "QUIT") break;
        tokens.erase(tokens.begin());
        try {
            cout << executeCommand(command, tokens, registry, journal, engine) << '\n';
        } catch (const Error &error) {
            string code = error.code;
            if (code.rfind("ERR_", 0) == 0) code = code.substr(4);
            cout << "ERR " << code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
