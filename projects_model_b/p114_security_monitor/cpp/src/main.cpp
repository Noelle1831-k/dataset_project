#include "common.hpp"

namespace engine {

using namespace std;

static vector<string> handle_command(const vector<string> &tokens, Registry &registry,
                                     Journal &journal, OperationEngine &engine) {
    string command = to_upper(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        return {};
    }
    map<string, string> pairs = parse_pairs(tokens);
    if (command == "REGISTER") {
        return engine.register_node(pairs);
    }
    if (command == "UPDATE") {
        return engine.update(pairs);
    }
    if (command == "REMOVE") {
        return engine.remove(pairs);
    }
    if (command == "INSPECT") {
        require_keys(pairs, {"id"}, {"id"});
        const Node *node = registry.get(pairs.at("id"));
        return node == nullptr ? vector<string>{"ERR NOT_FOUND"} :
            vector<string>{format_node(*node, journal.version)};
    }
    if (command == "FILTER") {
        return run_filter(registry, pairs);
    }
    if (command == "REPORT") {
        require_keys(pairs, {}, {});
        return {build_report(registry.all(), journal.version)};
    }
    if (command == "ROLLBACK") {
        return engine.rollback(pairs);
    }
    return {"ERR UNKNOWN_CMD"};
}

} // namespace engine

int main() {
    using namespace engine;
    using namespace std;
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (std::getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            vector<string> lines = handle_command(tokens, registry, journal, operations);
            for (const string &text : lines) {
                cout << text << '\n';
            }
            string command = to_upper(tokens[0]);
            if (command == "EXIT" || command == "QUIT") {
                break;
            }
        } catch (const Error &error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (const std::exception &) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
