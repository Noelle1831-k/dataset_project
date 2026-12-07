#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(OperationEngine &engine, const string &command,
                        const map<string, string> &args, bool &stop) {
    if (command == "REGISTER") return engine.handle_register(args);
    if (command == "UPDATE") return engine.handle_update(args);
    if (command == "REMOVE") return engine.handle_remove(args);
    if (command == "ROLLBACK") return engine.handle_rollback(args);
    if (command == "FILTER") return filter_records(engine.registry, args);
    if (command == "LEADERBOARD") return leaderboard(engine.registry, args);
    if (command == "REPORT") {
        enforce_arity(command, args);
        return MetricsCalculator(engine.registry).render();
    }
    if (command == "EXIT" || command == "QUIT") {
        enforce_arity(command, args);
        stop = true;
        return {};
    }
    return {"ERR UNKNOWN"};
}
}  // namespace

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        try {
            const ParsedLine parsed = parse_line(line);
            if (parsed.blank) continue;
            bool stop = false;
            const vector<string> output =
                dispatch(engine, parsed.command, parsed.args, stop);
            for (const string &item : output) cout << item << '\n';
            if (stop) break;
        } catch (const EngineError &error) {
            cout << "ERR " << error.code() << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL" << '\n';
        } catch (...) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
