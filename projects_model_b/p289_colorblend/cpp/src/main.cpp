#include "common.hpp"

using namespace std;
using namespace engine;

static string route(OperationEngine &engine, const vector<string> &tokens) {
    string command = lex_upper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "CREATE") return engine.create(args);
    if (command == "UPDATE") return engine.update(args);
    if (command == "REMOVE") return engine.remove(args);
    if (command == "ROLLBACK") return engine.rollback(args);
    if (command == "FILTER") {
        vector<Entity> chosen = srch_filter(engine.registry.values(), args);
        return "FILTER count=" + to_string(static_cast<i64>(chosen.size())) +
               " ids=" + srch_ids(chosen);
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) throw Failure("BAD_ARITY");
        i64 amount = lex_int(args[0], 0, 1000);
        vector<Entity> top = srch_leaderboard(engine.registry.values(), amount);
        return "LEADERBOARD count=" + to_string(static_cast<i64>(top.size())) +
               " ids=" + srch_ids(top);
    }
    if (command == "REPORT") {
        if (args.empty()) {
            return met_render_aggregate(met_evaluate(engine.registry.opacities()));
        }
        if (args.size() != 1) throw Failure("BAD_ARITY");
        const Entity &entity = engine.registry.get(args[0]);
        return met_render_entity(entity, ops_alert(entity));
    }
    throw Failure("UNKNOWN_CMD");
}

static int run() {
    Registry registry;
    OperationEngine engine(registry);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) continue;
        string head = lex_upper(tokens[0]);
        if (head == "EXIT" || head == "QUIT") break;
        try {
            cout << route(engine, tokens) << '\n';
        } catch (const Failure &failure) {
            cout << "ERR " << failure.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}

int main(void) {
    return run();
}
