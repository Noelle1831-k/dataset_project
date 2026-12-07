#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> route_command(OperationEngine& engine, SkillRegistry& registry,
                                    const Lexed& parsed, bool& stop) {
    stop = false;
    if (parsed.status == Status::Syntax) {
        return {"ERR SYNTAX"};
    }
    if (parsed.status == Status::BadArg) {
        return {"ERR ARG"};
    }
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        if (!parsed.values.empty()) {
            return {"ERR ARG"};
        }
        stop = true;
        return {};
    }
    if (parsed.command == "REGISTER") {
        return engine.register_skill(parsed.values);
    }
    if (parsed.command == "UPDATE") {
        return engine.update_skill(parsed.values);
    }
    if (parsed.command == "REMOVE") {
        return engine.remove_skill(parsed.values);
    }
    if (parsed.command == "ROLLBACK") {
        return engine.rollback_skills(parsed.values);
    }
    if (parsed.command == "QUERY") {
        return evaluate_query(registry, parsed.values);
    }
    if (parsed.command == "LEADERBOARD") {
        return evaluate_leaderboard(registry, parsed.values);
    }
    if (parsed.command == "REPORT") {
        return parsed.values.empty() ? evaluate_report(registry) : vector<string>{"ERR ARG"};
    }
    return {"ERR UNKNOWN"};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    SkillRegistry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        Lexed parsed;
        if (!parse_line(line, parsed)) {
            continue;
        }
        bool stop = false;
        vector<string> output = route_command(engine, registry, parsed, stop);
        for (const string& item : output) {
            cout << item << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
