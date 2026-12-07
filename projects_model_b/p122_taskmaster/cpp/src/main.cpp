#include "common.hpp"

using namespace std;
using namespace engine;

class TaskMasterCli {
public:
    Repository repo;
    Journal journal;
    OperationEngine engine;

    TaskMasterCli() : repo(), journal(repo.encodeState()), engine(repo, journal) {}

    string dispatch(const string &verb, const unordered_map<string, string> &args) {
        if (verb == "ADD") return engine.add(args);
        if (verb == "UPDATE") return engine.update(args);
        if (verb == "REMOVE") return engine.remove(args);
        if (verb == "ROLLBACK") return engine.rollback(args);
        if (verb == "FILTER") return filterTasks(repo, args);
        if (verb == "SCHEDULE") return schedule(repo, args);
        if (verb == "REPORT") return MetricsCalculator::render(MetricsCalculator::calculate(repo));
        throw EngineError(Status::Syntax);
    }
};

int main() {
    TaskMasterCli cli;
    string raw;
    while (getline(cin, raw)) {
        if (raw.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            Tokenized parsed = tokenizeLine(raw);
            if (parsed.verb == "EXIT" || parsed.verb == "QUIT") return 0;
            cout << cli.dispatch(parsed.verb, parsed.args) << '\n';
        } catch (const EngineError &error) {
            cout << "ERR " << statusCode(error.status) << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
