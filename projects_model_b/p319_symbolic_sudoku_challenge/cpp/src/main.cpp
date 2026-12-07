#include "common.hpp"
using namespace std;
using namespace engine;

static string dispatch(Engine &engine, const Request &request) {
    if (request.command == "INIT") return engine.init(request);
    if (request.command == "PLACE") return engine.place(request);
    if (request.command == "REMOVE") return engine.remove(request);
    if (request.command == "HINT") return engine.hint(request);
    if (request.command == "UNDO") return engine.undo(request);
    if (request.command == "CHECK") return engine.check(request);
    if (request.command == "STATS") return engine.stats(request);
    return "";
}

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            Request request = parse_request(line);
            if (request.command == "QUIT" || request.command == "EXIT") break;
            cout << dispatch(engine, request) << "\n";
        } catch (const EngineError &error) {
            cout << error.code << "\n";
        }
    }
    return 0;
}
