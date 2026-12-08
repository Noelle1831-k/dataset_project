#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

CommandResult create_command(Registry &registry, const map<string, string> &args) {
    vector<string> values = lexer::require_args(args, {"id", "w", "h", "bg"});
    Image &image = ops::create(registry,
        lexer::decode_id(values[0]),
        static_cast<int>(lexer::decode_int(values[1], 1)),
        static_cast<int>(lexer::decode_int(values[2], 1)),
        lexer::decode_color(values[3]));
    return {{metrics::create_line(image)}, false};
}

CommandResult rectangle_command(Registry &registry, const map<string, string> &args,
                                bool should_erase) {
    vector<string> values = lexer::require_args(args, {"id", "x", "y", "w", "h"});
    string id = lexer::decode_id(values[0]);
    int x = static_cast<int>(lexer::decode_int(values[1]));
    int y = static_cast<int>(lexer::decode_int(values[2]));
    int w = static_cast<int>(lexer::decode_int(values[3]));
    int h = static_cast<int>(lexer::decode_int(values[4]));
    if (should_erase) {
        ops::RectOutcome out = ops::erase(registry, id, x, y, w, h);
        return {{metrics::erase_line(*out.image, out.changed)}, false};
    }
    ops::RectOutcome out = ops::restore(registry, id, x, y, w, h);
    return {{metrics::restore_line(*out.image, out.changed)}, false};
}

CommandResult replace_command(Registry &registry, const map<string, string> &args) {
    vector<string> values = lexer::require_args(args, {"id", "bg"});
    Image &image = ops::replace(registry, lexer::decode_id(values[0]),
                                lexer::decode_color(values[1]));
    return {{metrics::replace_line(image)}, false};
}

CommandResult rollback_command(Registry &registry, const map<string, string> &args) {
    vector<string> values = lexer::require_args(args, {"id", "steps"});
    int steps = static_cast<int>(lexer::decode_int(values[1], 1));
    ops::RollbackOutcome out = ops::rollback(registry, lexer::decode_id(values[0]), steps);
    return {{metrics::rollback_line(*out.image, steps, out.old_revision)}, false};
}

CommandResult inspect_command(Registry &registry, const map<string, string> &args) {
    vector<string> values = lexer::require_args(args, {"id"});
    Image &image = ops::lookup(registry, lexer::decode_id(values[0]));
    return {{metrics::inspect_line(image)}, false};
}

CommandResult leaderboard_command(Registry &registry, const map<string, string> &args) {
    for (const auto &pair : args) {
        if (pair.first != "metric" && pair.first != "top" && pair.first != "state") {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
    }
    string metric = "coverage";
    string state = "all";
    auto metric_it = args.find("metric");
    auto state_it = args.find("state");
    auto top_it = args.find("top");
    if (metric_it != args.end()) metric = metric_it->second;
    if (state_it != args.end()) state = state_it->second;
    for (char &ch : metric) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (char &ch : state) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (metric != "coverage" && metric != "erased" && metric != "id") {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    if (state != "all" && state != "untouched" && state != "editing" && state != "ready") {
        throw Failure(Status::BadArg, "BAD_ARG");
    }
    int top = static_cast<int>(lexer::decode_int(top_it == args.end() ? "5" : top_it->second, 1, 100));
    search::Board board = search::leaderboard(registry, state, metric, top);
    vector<string> lines = {metrics::leaderboard_header(board.matched, board.rows.size())};
    for (size_t index = 0; index < board.rows.size(); ++index) {
        lines.push_back(metrics::leaderboard_row(static_cast<int>(index + 1), *board.rows[index]));
    }
    return {lines, false};
}

CommandResult dispatch(Registry &registry, const string &command,
                       const map<string, string> &args) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            throw Failure(Status::BadArg, "BAD_ARG");
        }
        return {{}, true};
    }
    if (command == "CREATE") return create_command(registry, args);
    if (command == "ERASE") return rectangle_command(registry, args, true);
    if (command == "RESTORE") return rectangle_command(registry, args, false);
    if (command == "REPLACE") return replace_command(registry, args);
    if (command == "ROLLBACK") return rollback_command(registry, args);
    if (command == "INSPECT") return inspect_command(registry, args);
    if (command == "LEADERBOARD") return leaderboard_command(registry, args);
    throw Failure(Status::BadArg, "UNKNOWN_COMMAND");
}
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    string line;
    while (getline(cin, line)) {
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }
        try {
            lexer::ParsedLine parsed = lexer::parse_line(line);
            CommandResult result = dispatch(registry, parsed.command, parsed.args);
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const Failure &failure) {
            cout << "ERR " << failure.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
