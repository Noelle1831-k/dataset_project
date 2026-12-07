#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const unordered_set<string>& update_keys() {
    static const unordered_set<string> keys = {"placed", "moves", "elapsed", "hints"};
    return keys;
}

vector<UpdateField> decode_updates(const vector<string>& tokens) {
    const auto raw = decode_key_values(tokens, update_keys());
    vector<UpdateField> fields;
    fields.reserve(raw.size());
    for (const auto& entry : raw) {
        fields.push_back(UpdateField{entry.first, decode_uint(entry.second)});
    }
    return fields;
}

vector<string> handle(const Command& command, OperationEngine& engine,
                      const Registry& registry) {
    if (command.verb == "REGISTER") {
        if (command.args.size() != 3) {
            fail(Status::Syntax);
        }
        const string id = decode_id(command.args[0]);
        const i64 difficulty = decode_uint(command.args[1], 1, 5);
        const i64 pieces = decode_uint(command.args[2], 4, 1000);
        return engine.register_board(id, difficulty, pieces);
    }
    if (command.verb == "UPDATE") {
        if (command.args.size() < 2) {
            fail(Status::Syntax);
        }
        const string id = decode_id(command.args[0]);
        const vector<UpdateField> fields =
            decode_updates(vector<string>(command.args.begin() + 1, command.args.end()));
        return engine.update(id, fields);
    }
    if (command.verb == "REMOVE") {
        if (command.args.size() != 1) {
            fail(Status::Syntax);
        }
        return engine.remove(decode_id(command.args[0]));
    }
    if (command.verb == "ROLLBACK") {
        if (command.args.size() != 1) {
            fail(Status::Syntax);
        }
        return engine.rollback(decode_uint(command.args[0], 1, 1000000));
    }
    if (command.verb == "FILTER") {
        return render_filter(filter_boards(registry, decode_filters(command.args)));
    }
    if (command.verb == "LEADERBOARD") {
        if (command.args.size() > 1) {
            fail(Status::Syntax);
        }
        i64 limit = 10;
        if (!command.args.empty()) {
            const auto decoded = decode_key_values(command.args, {"top"});
            limit = decode_uint(decoded.front().second, 1, 100);
        }
        return render_leaderboard(leaderboard(registry, limit));
    }
    fail(Status::Unknown);
}

bool blank_line(const string& line) {
    for (unsigned char value : line) {
        if (!isspace(value)) {
            return false;
        }
    }
    return true;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) {
            continue;
        }
        try {
            const Command command = tokenize(line);
            if (command.verb == "EXIT" || command.verb == "QUIT") {
                if (!command.args.empty()) {
                    fail(Status::Syntax);
                }
                break;
            }
            const vector<string> response = handle(command, engine, registry);
            for (const string& output : response) {
                cout << output << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << status_code(error.code) << '\n';
        }
    }
    journal.clear();
    return 0;
}
