#include "../src/common.hpp"

using namespace std;
using namespace engine;

static vector<string> dispatch(const Tokens& tokens, OperationEngine& operations,
                               SearchTools& search, Registry& registry) {
    const string& command = tokens.command;
    if (command == "REGISTER") {
        return operations.handle_register(tokens);
    }
    if (command == "UPDATE") {
        return operations.handle_update(tokens);
    }
    if (command == "REMOVE") {
        return operations.handle_remove(tokens);
    }
    if (command == "ROLLBACK") {
        return operations.handle_rollback(tokens);
    }
    if (command == "FILTER") {
        return search.filter(tokens);
    }
    if (command == "LEADERBOARD") {
        return search.leaderboard(tokens);
    }
    if (command == "REPORT") {
        if (!tokens.values.empty()) {
            fail("ARG");
        }
        return render_report(registry);
    }
    fail("UNKNOWN");
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    SearchTools search(registry);
    string raw;
    while (getline(cin, raw)) {
        size_t first = raw.find_first_not_of(" \t\r\n\v\f");
        if (first == string::npos) {
            continue;
        }
        istringstream head(raw);
        string verb;
        head >> verb;
        if (verb == "EXIT" || verb == "QUIT") {
            break;
        }
        try {
            Tokens tokens = tokenize_line(raw);
            vector<string> output = dispatch(tokens, operations, search, registry);
            for (const string& line : output) {
                cout << line << '\n';
            }
        } catch (const CliError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
