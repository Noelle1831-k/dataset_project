#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string statusText(Status status) {
    switch (status) {
        case Status::Syntax: return "ERR SYNTAX";
        case Status::BadArg: return "ERR ARG";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Exists: return "ERR EXISTS";
        case Status::Range: return "ERR RANGE";
        case Status::Empty: return "ERR EMPTY";
        case Status::Command: return "ERR COMMAND";
        case Status::Internal: return "ERR INTERNAL";
        default: return "";
    }
}

void printResult(Status status, const string &line) {
    cout << (status == Status::Ok ? line : statusText(status)) << '\n';
}

bool handleLine(const vector<string> &tokens, Registry &registry, Journal &journal) {
    string command = Lexer::upper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        cout << "BYE\n";
        return true;
    }
    if (command == "REGISTER") {
        string line;
        printResult(Ops::create(registry, journal, args, line), line);
    } else if (command == "UPDATE") {
        string line;
        printResult(Ops::update(registry, journal, args, line), line);
    } else if (command == "REMOVE") {
        string line;
        printResult(Ops::remove(registry, journal, args, line), line);
    } else if (command == "ROLLBACK") {
        string line;
        printResult(Ops::rollback(registry, journal, args, line), line);
    } else if (command == "FILTER") {
        SearchSpec spec;
        if (!Search::parseFilters(args, spec)) {
            cout << "ERR ARG\n";
        } else {
            vector<Task> rows = Search::filtered(registry.all(), spec);
            for (const string &line : Metrics::renderRows(rows)) cout << line << '\n';
        }
    } else if (command == "LEADERBOARD") {
        i64 limit = 0;
        if (args.size() != 1) {
            cout << "ERR SYNTAX\n";
        } else if (!Lexer::parseInteger(args[0], limit) || limit < 0 || limit > 100) {
            cout << "ERR ARG\n";
        } else {
            vector<Task> ranked = Search::leaderboard(
                registry.all(), static_cast<int>(limit));
            for (const string &line : Metrics::renderLeaderboard(ranked)) {
                cout << line << '\n';
            }
        }
    } else if (command == "REPORT") {
        if (!args.empty()) {
            cout << "ERR SYNTAX\n";
        } else {
            cout << Metrics::renderReport(Metrics::compute(registry.all())) << '\n';
        }
    } else {
        cout << "ERR COMMAND\n";
    }
    return false;
}

} // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = Lexer::tokenize(line);
        if (tokens.empty()) continue;
        if (handleLine(tokens, registry, journal)) break;
    }
    return 0;
}
