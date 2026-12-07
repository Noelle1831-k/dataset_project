#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

void emit(const vector<string> &lines) {
    for (const string &line : lines) {
        cout << line << "\n";
    }
}

}  // namespace

int engine::run(istream &input) {
    OperationEngine engine;
    string raw;
    while (getline(input, raw)) {
        vector<string> tokens = split_tokens(raw);
        if (tokens.empty()) {
            continue;
        }
        try {
            string command = decode_command(tokens[0]);
            if (command == "EXIT" || command == "QUIT") {
                break;
            }
            if (command == "REGISTER") {
                emit(engine.register_session(tokens));
            } else if (command == "LOG") {
                emit(engine.log_practice(tokens));
            } else if (command == "REMOVE") {
                emit(engine.remove_session(tokens));
            } else if (command == "FILTER") {
                FilterQuery query = decode_filter(tokens);
                emit(apply_filter(engine.registry, query));
            } else if (command == "LEADERBOARD") {
                require_arity(tokens, 2);
                i64 k = decode_int(tokens[1], 1, 100);
                emit(build_leaderboard(engine.registry, k));
            } else if (command == "REPORT") {
                require_arity(tokens, 2);
                string lang = decode_ident(tokens[1]);
                emit(render_report(engine.registry, lang));
            } else if (command == "ROLLBACK") {
                require_arity(tokens, 2);
                i64 steps = decode_int(tokens[1], 0, 1000);
                i64 undone = engine.journal.undo(engine.registry, steps);
                emit({"OK rolled_back=" + to_string(undone) + " journal="
                    + to_string(engine.journal.size()) + " entities="
                    + to_string(engine.registry.count())});
            } else {
                throw EngineError(Status::BadArg, "BAD_CMD");
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    return engine::run(cin);
}
