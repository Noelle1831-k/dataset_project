#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    SearchEngine search(registry);
    string line;
    while (getline(cin, line)) {
        Parsed parsed = parse_line(line);
        if (parsed.command.empty()) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        Result result;
        bool stop = false;
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (parsed.args.empty()) {
                stop = true;
            } else {
                result = {false, {"ERR ARG"}};
                stop = true;
            }
        } else if (parsed.command == "REPORT") {
            if (!parsed.args.empty()) {
                result = {false, {"ERR ARG"}};
            } else {
                result = {true, evaluate_metrics(registry)};
            }
        } else if (parsed.command == "FILTER") {
            result = search.filter_jobs(parsed);
        } else if (parsed.command == "REGISTER") {
            result = operations.register_job(parsed);
        } else if (parsed.command == "UPDATE") {
            result = operations.update(parsed);
        } else if (parsed.command == "FINALIZE") {
            result = operations.finalize(parsed);
        } else if (parsed.command == "REMOVE") {
            result = operations.remove_job(parsed);
        } else if (parsed.command == "ROLLBACK") {
            result = operations.rollback(parsed);
        } else {
            result = {false, {"ERR COMMAND"}};
        }
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
