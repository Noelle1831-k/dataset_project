#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<pair<string, string>> decode_updates(const vector<string>& tokens) {
    vector<pair<string, string>> changes;
    for (const auto& pair : split_pairs(tokens)) {
        if (pair.first == "style") {
            changes.emplace_back(pair.first, decode_choice(pair.second, STYLES));
        } else if (pair.first == "effect") {
            changes.emplace_back(pair.first, decode_choice(pair.second, EFFECTS));
        } else if (pair.first == "width") {
            changes.emplace_back(pair.first, to_string(decode_int(pair.second, 1, 2000)));
        } else {
            changes.emplace_back(pair.first, to_string(decode_int(pair.second, 0, 500)));
        }
    }
    return changes;
}

string dispatch(const vector<string>& tokens, Registry& registry, Journal& journal,
                OperationEngine& engine) {
    const string& command = tokens[0];
    if (command == "EXIT" || command == "QUIT") return string();
    if (command == "REGISTER") {
        if (tokens.size() != 6) throw ProtocolError{Status::BadArg, "SYNTAX"};
        Frame frame = build_frame(decode_id(tokens[1]), decode_choice(tokens[2], STYLES),
                                  decode_int(tokens[3], 1, 2000),
                                  decode_int(tokens[4], 0, 500),
                                  decode_choice(tokens[5], EFFECTS));
        return engine.register_frame(frame);
    }
    if (command == "UPDATE") {
        if (tokens.size() < 3) throw ProtocolError{Status::BadArg, "SYNTAX"};
        vector<string> raw(tokens.begin() + 2, tokens.end());
        return engine.update(decode_id(tokens[1]), decode_updates(raw));
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) throw ProtocolError{Status::BadArg, "SYNTAX"};
        return engine.remove(decode_id(tokens[1]));
    }
    if (command == "ROLLBACK") {
        if (tokens.size() != 2) throw ProtocolError{Status::BadArg, "SYNTAX"};
        return engine.rollback(static_cast<size_t>(decode_int(tokens[1], 1, 1000000)));
    }
    if (command == "FILTER") {
        vector<string> raw(tokens.begin() + 1, tokens.end());
        return filter_frames(registry.all_frames(), decode_filter_clauses(raw));
    }
    if (command == "LEADERBOARD") {
        if (tokens.size() != 2) throw ProtocolError{Status::BadArg, "SYNTAX"};
        return leaderboard(registry.all_frames(), decode_int(tokens[1], 1, 100));
    }
    if (command == "REPORT") {
        if (tokens.size() == 1 || (tokens.size() == 2 && tokens[1] == "ALL")) {
            return summarize(registry.all_frames());
        }
        if (tokens.size() == 2) {
            return detail(registry.get(decode_id(tokens[1])), journal.revision());
        }
        throw ProtocolError{Status::BadArg, "SYNTAX"};
    }
    throw ProtocolError{Status::BadArg, "UNKNOWN_COMMAND"};
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        try {
            const string output = dispatch(tokens, registry, journal, engine);
            if (output.empty() && (tokens[0] == "EXIT" || tokens[0] == "QUIT")) break;
            cout << output << '\n';
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
