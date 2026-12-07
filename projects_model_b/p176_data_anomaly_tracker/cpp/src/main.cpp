#include "common.hpp"
using namespace std;
using namespace engine;

pair<vector<string>, bool> engine::dispatch(OperationEngine& engine, const string& command, const Tokens& tokens) {
    if (command == "REGISTER") return {engine.register_series(tokens), false};
    if (command == "SAMPLE") return {engine.sample(tokens), false};
    if (command == "UPDATE") return {engine.update(tokens), false};
    if (command == "REMOVE") return {engine.remove_series(tokens), false};
    if (command == "FILTER") return {SearchEngine::filter(engine.registry(), tokens), false};
    if (command == "REPORT") return {MetricsCalculator::report(engine.registry(), tokens), false};
    if (command == "ROLLBACK") return {engine.rollback(tokens), false};
    if (command == "EXIT") {
        if (!tokens.empty()) throw ProtocolError(Status::BadArg);
        return {{}, true};
    }
    throw ProtocolError(Status::Unknown);
}

int engine::run(istream& input, ostream& output) {
    OperationEngine engine;
    string line;
    while (getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            pair<string, Tokens> parsed = Lexer::command(line);
            pair<vector<string>, bool> result = dispatch(engine, parsed.first, parsed.second);
            for (const string& value : result.first) output << value << '\n';
            if (result.second) break;
        } catch (const ProtocolError& error) {
            output << "ERR " << status_text(error.status) << '\n';
        } catch (const exception&) {
            output << "ERR BAD_ARG\n";
        }
    }
    return 0;
}

int main() {
    return engine::run(cin, cout);
}
