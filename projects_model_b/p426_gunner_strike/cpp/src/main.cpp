#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static Result route(OperationEngine &engine, const Request &request, bool &stop) {
    const map<string, string> &pairs = request.pairs;
    const string &command = request.command;
    if (command == "EXIT" || command == "QUIT") {
        if (request.valid && !pairs.empty()) return failure(Status::Syntax);
        stop = true;
        return Result{Status::Ok, {"BYE"}};
    }
    if (command == "INIT") {
        if (!request.valid) return failure(Status::Syntax);
        return engine.init(pairs);
    }
    if (command == "MOVE") {
        if (!request.valid) return failure(Status::Syntax);
        return engine.move(pairs);
    }
    if (command == "ENGAGE") {
        if (!request.valid) return failure(Status::Syntax);
        return engine.engage(pairs);
    }
    if (command == "UPGRADE") {
        if (!request.valid) return failure(Status::Syntax);
        return engine.upgrade(pairs);
    }
    if (command == "ROLLBACK") {
        if (!request.valid) return failure(Status::Syntax);
        return engine.rollback(pairs);
    }
    if (command == "QUERY") {
        if (!request.valid) return failure(Status::Syntax);
        return runQuery(engine.state, engine.registry, pairs);
    }
    if (command == "REPORT") {
        if (request.valid && !pairs.empty()) return failure(Status::Syntax);
        return buildReport(engine.state, engine.registry, engine.journal);
    }
    return failure(Status::Command);
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trimCopy(raw);
        if (line.empty() || line[0] == '#') continue;
        Request request = decodeRequest(raw);
        if (!request.present) continue;
        bool stop = false;
        Result result = route(engine, request, stop);
        if (result.status == Status::Ok) {
            for (const string &text : result.lines) cout << text << '\n';
        } else {
            cout << "ERR " << statusCode(result.status) << '\n';
        }
        if (stop) break;
    }
    return 0;
}
