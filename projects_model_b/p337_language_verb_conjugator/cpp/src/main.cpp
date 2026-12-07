#include "common.hpp"
#include <cctype>

namespace engine {
using namespace std;

static bool is_blank(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

static int run_loop() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    SearchService search(registry);
    MetricsCalculator metrics(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) continue;
        try {
            Tokenized input = tokenize(line);
            if (input.command == "EXIT" || input.command == "QUIT") {
                require_keys(input, {});
                break;
            }
            Result result{false, {}};
            if (input.command == "REGISTER") result = operations.create(input);
            else if (input.command == "CONJUGATE") result = operations.drill(input);
            else if (input.command == "UPDATE") result = operations.update(input);
            else if (input.command == "REMOVE") result = operations.erase(input);
            else if (input.command == "ROLLBACK") {
                require_keys(input, {});
                string message;
                journal.rollback(registry, message);
                result = {true, {message}};
            } else if (input.command == "REPORT") {
                require_keys(input, {});
                result = metrics.report();
            } else if (input.command == "SEARCH") {
                result = search.handle(input);
            } else {
                result = {false, {"ERR SYNTAX"}};
            }
            for (const string &output : result.lines) cout << output << '\n';
        } catch (const LexError &error) {
            cout << "ERR " << status_code(error.code) << '\n';
        } catch (...) {
            cout << "ERR STATE" << '\n';
        }
    }
    return 0;
}
}

int main() {
    return engine::run_loop();
}
