#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_text(Status code) {
    switch (code) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        case Status::State: return "STATE";
        case Status::Full: return "FULL";
        case Status::Empty: return "EMPTY";
        case Status::Command: return "COMMAND";
        default: return "STATE";
    }
}

vector<string> engine::dispatch(OperationEngine& engine_object, const string& command,
                                const vector<string>& args) {
    if (command == "REGISTER") {
        if (args.size() != 3) throw EngineError(Status::Syntax);
        string id = parse_quest_id(args[0]);
        i64 reward = parse_integer(args[1], 0, MAX_REWARD);
        vector<i64> targets = parse_targets(args[2]);
        return engine_object.register_quest(id, reward, targets);
    }
    if (command == "ADVANCE") {
        if (args.size() != 3) throw EngineError(Status::Syntax);
        string id = parse_quest_id(args[0]);
        i64 objective = parse_integer(args[1], 1, 4);
        i64 amount = parse_integer(args[2], 1, MAX_AMOUNT);
        return engine_object.advance(id, static_cast<int>(objective), amount);
    }
    if (command == "COMPLETE") {
        if (args.size() != 1) throw EngineError(Status::Syntax);
        return engine_object.complete(parse_quest_id(args[0]));
    }
    if (command == "ROLLBACK") {
        if (args.size() != 1) throw EngineError(Status::Syntax);
        return engine_object.rollback(parse_integer(args[0], 1, MAX_ROLLBACK));
    }
    if (command == "FILTER") {
        if (args.empty()) throw EngineError(Status::Syntax);
        if (engine_object.registry().empty()) throw EngineError(Status::Empty);
        return filter_quests(engine_object.registry().all(), parse_filters(args));
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) throw EngineError(Status::Syntax);
        i64 count = parse_integer(args[0], 1, 10);
        if (engine_object.registry().empty()) throw EngineError(Status::Empty);
        return build_leaderboard(engine_object.registry().all(), count);
    }
    if (command == "REPORT") {
        if (!args.empty()) throw EngineError(Status::Syntax);
        if (engine_object.registry().empty()) throw EngineError(Status::Empty);
        return render_report(engine_object.registry().all(), engine_object.xp());
    }
    throw EngineError(Status::Command);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine_object;
    string line;
    while (std::getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        std::transform(command.begin(), command.end(), command.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        try {
            vector<string> output = dispatch(engine_object, command, args);
            for (const string& item : output) cout << item << '\n';
        } catch (const EngineError& error) {
            cout << "ERR " << status_text(error.code()) << '\n';
        }
    }
    return 0;
}
