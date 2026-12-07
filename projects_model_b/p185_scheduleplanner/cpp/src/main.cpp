#include "common.hpp"

using namespace std;
using namespace engine;

CommandResult engine::handle_command(const string &command, const Args &args,
                                     OperationEngine &engine) {
    if (command == "REGISTER") {
        return CommandResult{{engine.register_task(args)}, false};
    }
    if (command == "UPDATE") {
        return CommandResult{{engine.update(args)}, false};
    }
    if (command == "REMOVE") {
        return CommandResult{{engine.remove(args)}, false};
    }
    if (command == "ROLLBACK") {
        return CommandResult{{engine.rollback(args)}, false};
    }
    if (command == "FILTER") {
        vector<Task> selected = filter_tasks(engine.all_tasks(), args);
        vector<string> lines;
        for (const Task &task : selected) {
            lines.push_back(task_line(task));
        }
        lines.push_back("FILTER count=" + to_string(selected.size()));
        return CommandResult{lines, false};
    }
    if (command == "LEADERBOARD") {
        require_keys(args, {"k"}, {});
        i64 k = args.find("k") == args.end() ? 5 : decode_int(args, "k").value();
        if (k < 1 || k > 20) {
            throw ProtocolError(Status::Domain);
        }
        vector<Task> ranked = leaderboard(engine.all_tasks(), k);
        vector<string> lines;
        for (size_t index = 0; index < ranked.size(); ++index) {
            lines.push_back(rank_line(static_cast<i64>(index + 1), ranked[index]));
        }
        lines.push_back("LEADERBOARD count=" + to_string(ranked.size()));
        return CommandResult{lines, false};
    }
    if (command == "REPORT") {
        require_keys(args, {}, {});
        return CommandResult{{report_line(engine.all_tasks())}, false};
    }
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            throw ProtocolError(Status::Arg);
        }
        return CommandResult{{}, true};
    }
    throw ProtocolError(Status::UnknownCommand);
}

int engine::run_stream(istream &input) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        try {
            Args args = parse_args(vector<string>(tokens.begin() + 1, tokens.end()));
            CommandResult result = handle_command(tokens[0], args, engine);
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.what() << '\n';
        }
    }
    return 0;
}

int main() {
    return run_stream(cin);
}
