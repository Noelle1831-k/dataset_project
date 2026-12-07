#include "common.hpp"

using namespace std;
using namespace engine;

Outcome engine::dispatch_command(const Command &command, OperationEngine &operations,
                                 const Registry &registry) {
    if (command.name == "REGISTER") return operations.register_entry(command.fields);
    if (command.name == "UPDATE") return operations.update_entry(command.fields);
    if (command.name == "REMOVE") return operations.remove_entry(command.fields);
    if (command.name == "ROLLBACK") return operations.rollback(command.fields);
    if (command.name == "FILTER") return execute_filter(registry, command.fields);
    if (command.name == "LEADERBOARD") return execute_leaderboard(registry, command.fields);
    if (command.name == "REPORT") return build_report(registry);
    if (command.name == "EXIT" || command.name == "QUIT") return Outcome{{}, true};
    return Outcome{{"ERR SYNTAX"}, false};
}

int engine::run_stream(std::istream &input, std::ostream &output) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    bool stop = false;
    while (std::getline(input, line)) {
        if (stop) break;
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        try {
            Command command = tokenize_line(line);
            Outcome outcome = dispatch_command(command, operations, registry);
            for (const string &result : outcome.lines) output << result << '\n';
            stop = outcome.stop;
        } catch (const ProtocolError &error) {
            output << "ERR " << status_code(error.status()) << '\n';
        } catch (const exception &) {
            output << "ERR ARG\n";
        }
    }
    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    return engine::run_stream(std::cin, std::cout);
}
