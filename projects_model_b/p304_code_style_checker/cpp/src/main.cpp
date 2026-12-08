#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string normalizeCommand(string value) {
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}

vector<string> route(const vector<string> &tokens, OperationEngine &engine, Registry &registry,
                     const MetricsCalculator &calculator, bool &stop) {
    string command = normalizeCommand(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    if (command == "REGISTER") {
        return engine.register_file(tokens);
    }
    if (command == "AUDIT") {
        return engine.audit_file(tokens);
    }
    if (command == "REMOVE") {
        return engine.remove_file(tokens);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(tokens);
    }
    if (command == "FILTER") {
        return srch_filter(registry, tokens);
    }
    if (command == "LEADERBOARD") {
        return srch_leaderboard(registry, tokens);
    }
    if (command == "REPORT") {
        return met_report(registry, tokens, calculator);
    }
    return {"ERR UNKNOWN_COMMAND"};
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    MetricsCalculator calculator;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> lines = route(tokens, engine, registry, calculator, stop);
        for (const string &output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
