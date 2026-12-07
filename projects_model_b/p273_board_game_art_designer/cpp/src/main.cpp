#include "common.hpp"
using namespace std;
using namespace engine;

static bool known(const std::string& command) {
    return command == "REGISTER" || command == "UPDATE" || command == "REMOVE" ||
        command == "ROLLBACK" || command == "FILTER" || command == "LEADERBOARD" ||
        command == "REPORT" || command == "INSPECT";
}

static Code dispatch(const Parsed& parsed, OperationEngine& engine, vector<string>& lines) {
    if (parsed.cmd == "REGISTER") return engine.register_asset(parsed.fields, lines);
    if (parsed.cmd == "UPDATE") return engine.update_asset(parsed.fields, lines);
    if (parsed.cmd == "REMOVE") return engine.remove_asset(parsed.fields, lines);
    if (parsed.cmd == "ROLLBACK") return engine.rollback_asset(parsed.fields, lines);
    if (parsed.cmd == "FILTER") return filter_assets(engine.registry(), parsed.fields, lines);
    if (parsed.cmd == "LEADERBOARD") return make_leaderboard(engine.registry(), parsed.fields, lines);
    if (parsed.cmd == "INSPECT") {
        Asset asset;
        Code code = engine.inspect(parsed.fields, asset);
        if (code == Code::Ok) lines.push_back(format_asset(asset));
        return code;
    }
    if (!parsed.fields.data.empty()) return Code::BadArg;
    lines.push_back(report(engine.registry()));
    return Code::Ok;
}

static bool blank(const std::string& line) {
    return line.find_first_not_of(" \t\r\n\v\f") == std::string::npos;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        Parsed parsed = parse_line(line);
        if (!parsed.ok) {
            if (!blank(line)) cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") break;
        if (!known(parsed.cmd)) {
            cout << "ERR UNKNOWN_COMMAND\n";
            continue;
        }
        vector<string> lines;
        Code code = dispatch(parsed, engine, lines);
        if (code == Code::Ok) {
            for (const string& item : lines) cout << item << "\n";
        } else {
            cout << "ERR " << code_name(code) << "\n";
        }
    }
    return 0;
}
