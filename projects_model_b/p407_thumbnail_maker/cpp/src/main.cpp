#include "common.hpp"

using namespace std;
using namespace engine;

static void emit(const Result &result) {
    if (result.status == Status::Ok) {
        for (const string &line : result.lines) {
            cout << line << '\n';
        }
    } else {
        cout << "ERR " << status_code(result.status) << '\n';
    }
}

static void route(const vector<string> &tokens, OperationEngine &engine,
                  Registry &registry, JournalLog &journal,
                  const MetricsCalculator &metrics) {
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "CREATE" || command == "UPDATE"
        || command == "REMOVE" || command == "RENDER") {
        Result result;
        if (command == "CREATE") result = engine.create(args);
        else if (command == "UPDATE") result = engine.update(args);
        else if (command == "REMOVE") result = engine.remove(args);
        else result = engine.render(args);
        if (result.status == Status::Ok) {
            journal.record(command, registry.snapshot());
        }
        emit(result);
        return;
    }
    if (command == "FILTER") {
        emit(filter_projects(registry, args));
    } else if (command == "LEADERBOARD") {
        emit(leaderboard(registry, args));
    } else if (command == "REPORT") {
        if (args.empty()) {
            string line = metrics.summary_line();
            cout << (line.empty() ? "ERR EMPTY" : line) << '\n';
        } else if (args.size() == 1 && valid_identifier(args[0])) {
            string line = metrics.project_line(args[0]);
            cout << (line.empty() ? "ERR NOT_FOUND" : line) << '\n';
        } else {
            cout << "ERR ARG\n";
        }
    } else if (command == "ROLLBACK") {
        if (args.size() != 1) {
            cout << "ERR SYNTAX\n";
            return;
        }
        i64 steps = 0;
        if (!parse_int(args[0], steps)) {
            cout << "ERR ARG\n";
            return;
        }
        if (steps < INT_MIN || steps > INT_MAX) {
            cout << (journal.history() == 0 ? "ERR EMPTY" : "ERR ARG") << '\n';
            return;
        }
        JournalLog::RollbackResult rollback_result =
            journal.rollback(registry, static_cast<int>(steps));
        if (rollback_result.status == Status::Ok) {
            cout << "OK ROLLBACK steps=" << steps
                 << " remaining=" << rollback_result.remaining << '\n';
        } else {
            emit(Result{rollback_result.status, {}});
        }
    } else {
        cout << "ERR SYNTAX\n";
    }
}

int main() {
    Registry registry;
    OperationEngine engine(registry);
    JournalLog journal(registry.snapshot());
    MetricsCalculator metrics(registry);
    string line;
    while (getline(cin, line)) {
        Tokenized parsed = split_line(line);
        if (!parsed.ok) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.tokens.empty()) {
            continue;
        }
        string command = parsed.tokens[0];
        for (char &ch : command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        route(parsed.tokens, engine, registry, journal, metrics);
    }
    return 0;
}
