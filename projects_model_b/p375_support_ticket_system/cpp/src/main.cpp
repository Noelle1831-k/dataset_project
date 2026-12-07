#include "common.hpp"
using namespace std;
using namespace engine;

static string trim_line(const string& raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) ++begin;
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) --end;
    return raw.substr(begin, end - begin);
}

static vector<string> dispatch(OperationEngine& engine, const Registry& registry,
                               const string& command,
                               const unordered_map<string, string>& pairs) {
    if (command == "REGISTER") return engine.register_ticket(pairs);
    if (command == "UPDATE") return engine.update_ticket(pairs);
    if (command == "REMOVE") return engine.remove_ticket(pairs);
    if (command == "ROLLBACK") return engine.rollback(pairs);
    if (command == "INSPECT") return engine.inspect(pairs);
    if (command == "FILTER") return search_filter(registry, pairs);
    if (command == "LEADERBOARD") return search_leaderboard(registry, pairs);
    return ops_fail(Status::Command);
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) continue;
        Command parsed = lex_parse(line);
        if (parsed.error == "EMPTY") continue;
        if (parsed.name == "EXIT" || parsed.name == "QUIT") break;
        if (!parsed.ok || !parsed.error.empty()) {
            cout << "ERR " << (parsed.error.empty() ? "SYNTAX" : parsed.error) << '\n';
            continue;
        }
        for (const string& output : dispatch(engine, registry, parsed.name, parsed.pairs)) {
            cout << output << '\n';
        }
    }
    return 0;
}
