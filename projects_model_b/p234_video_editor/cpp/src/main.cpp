#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine &engine, const vector<string> &tokens) {
    vector<string> body(tokens.begin() + 1, tokens.end());
    if (tokens[0] == "IMPORT") return engine.handleImport(body);
    if (tokens[0] == "PLACE") return engine.handlePlace(body);
    if (tokens[0] == "MODIFY") return engine.handleModify(body);
    if (tokens[0] == "REMOVE") return engine.handleRemove(body);
    if (tokens[0] == "ROLLBACK") return engine.handleRollback(body);
    if (tokens[0] == "FILTER") return engine.handleFilter(body);
    if (tokens[0] == "REPORT") return engine.handleReport(body);
    throw ProtocolError("SYNTAX");
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        try {
            vector<string> lines = dispatch(engine, tokens);
            for (const string &line : lines) {
                cout << line << "\n";
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR STATE\n";
        }
    }
    return 0;
}
