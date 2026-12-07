#include "common.hpp"

namespace engine {
using namespace std;

static vector<string> dispatch(const Command &command, Registry &repository,
                               OperationEngine &engine, Journal &journal) {
    if (command.verb == "EXIT" || command.verb == "QUIT") {
        if (!command.args.empty()) throw CliError("SYNTAX");
        return {};
    }
    if (command.verb == "INIT") return {engine.init_agent(command.args)};
    if (command.verb == "ENGAGE") return {engine.engage(command.args)};
    if (command.verb == "RESUPPLY") return {engine.resupply(command.args)};
    if (command.verb == "ROLLBACK") {
        require_keys(command.args, {"steps"}, {"steps"});
        const i64 steps = read_int(command.args, "steps", 1, 1000);
        const auto result = journal.rollback(repository, steps);
        ostringstream out;
        out << "OK ROLLBACK steps=" << result.first << " restored=" << repository.size()
            << " history=" << result.second;
        return {out.str()};
    }
    if (command.verb == "FILTER") return filter_agents(repository, command.args);
    if (command.verb == "LEADERBOARD") return leaderboard(repository, command.args);
    if (command.verb == "REPORT") return report(repository, command.args);
    return {"ERR UNKNOWN_COMMAND"};
}

int run() {
    Registry repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        try {
            Command command;
            if (!parse_line(line, command)) continue;
            bool stop = false;
            if (command.verb == "EXIT" || command.verb == "QUIT") {
                if (!command.args.empty()) throw CliError("SYNTAX");
                stop = true;
            } else {
                for (const string &item : dispatch(command, repository, engine, journal)) {
                    cout << item << '\n';
                }
            }
            if (stop) break;
        } catch (const CliError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR BAD_ARG" << '\n';
        }
    }
    return 0;
}
} // namespace engine

int main() {
    return engine::run();
}
