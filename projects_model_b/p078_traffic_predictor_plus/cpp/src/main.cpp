#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(OperationEngine &engine, const Registry &repository,
                        const string &command, const Pairs &pairs) {
    if (command == "REGISTER") {
        return engine.handle_register(pairs);
    }
    if (command == "UPDATE") {
        return engine.handle_update(pairs);
    }
    if (command == "REMOVE") {
        return engine.handle_remove(pairs);
    }
    if (command == "ROLLBACK") {
        return engine.handle_rollback(pairs);
    }
    if (command == "PREDICT") {
        return srch_forecast(repository, pairs);
    }
    if (command == "ROUTE") {
        return srch_route(repository, pairs);
    }
    if (command == "REPORT") {
        return srch_report(repository, pairs);
    }
    throw EngineError("UNKNOWN");
}

string trim_line(const string &raw) {
    const size_t begin = raw.find_first_not_of(" \t\r");
    if (begin == string::npos) {
        return "";
    }
    const size_t end = raw.find_last_not_of(" \t\r");
    return raw.substr(begin, end - begin + 1);
}

int run_loop() {
    Registry repository;
    JournalLog journal;
    OperationEngine engine(repository, journal);
    string raw;
    while (getline(cin, raw)) {
        const string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        try {
            const ParsedLine parsed = lex_tokenize(line);
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (!parsed.tokens.empty()) {
                    throw EngineError("SYNTAX");
                }
                return 0;
            }
            const Pairs pairs = lex_pairs(parsed.tokens);
            const vector<string> responses = dispatch(engine, repository, parsed.command, pairs);
            for (const string &response : responses) {
                cout << response << '\n';
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}

}  // namespace

int main(void) {
    return run_loop();
}
