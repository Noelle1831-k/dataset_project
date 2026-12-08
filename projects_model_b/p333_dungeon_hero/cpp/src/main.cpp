#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kCommands = {"REGISTER", "ACT", "ROLLBACK", "FILTER",
                                  "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
const i64 kPairLimit = 1000000000;

string join_lines(const vector<string> &lines) {
    string rendered;
    for (size_t index = 0; index < lines.size(); index += 1) {
        if (index != 0) {
            rendered.push_back('\n');
        }
        rendered += lines[index];
    }
    return rendered;
}
}

class DungeonCli {
public:
    DungeonCli() : engine_(registry_, journal_) {}
    pair<string, bool> handle(const string &line);
private:
    string do_register(const vector<string> &args);
    string do_act(const vector<string> &args);
    string do_rollback(const vector<string> &args);
    string do_filter(const vector<string> &args);
    string do_leaderboard(const vector<string> &args);
    string do_report(const vector<string> &args);
    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

string DungeonCli::do_register(const vector<string> &args) {
    const vector<string> allowed = {"hero", "class", "hp", "atk", "def", "gold", "floor"};
    Values values;
    if (!lex_unpack(args, allowed, allowed, values)) {
        return "ERR SYNTAX";
    }
    string id = values.at("hero");
    if (!dom_valid_id(id)) {
        return "ERR ARGS";
    }
    return engine_.register_hero(values, id);
}

string DungeonCli::do_act(const vector<string> &args) {
    const vector<string> allowed = {"hero", "action", "power"};
    Values values;
    if (!lex_unpack(args, allowed, allowed, values)) {
        return "ERR SYNTAX";
    }
    string id = values.at("hero");
    if (!dom_valid_id(id)) {
        return "ERR ARGS";
    }
    return engine_.act(values, id);
}

string DungeonCli::do_rollback(const vector<string> &args) {
    const vector<string> allowed = {"hero", "steps"};
    Values values;
    if (!lex_unpack(args, allowed, allowed, values)) {
        return "ERR SYNTAX";
    }
    string id = values.at("hero");
    if (!dom_valid_id(id)) {
        return "ERR ARGS";
    }
    i64 steps = 0;
    bool ok = lex_to_int(values.at("steps"), 1, 64, steps);
    return engine_.rollback(id, ok, steps);
}

string DungeonCli::do_filter(const vector<string> &args) {
    const vector<string> allowed = {"class", "status", "min_score", "max_hp"};
    Values values;
    if (!lex_unpack(args, allowed, {}, values)) {
        return "ERR SYNTAX";
    }
    if (values.empty()) {
        return "ERR ARGS";
    }
    string cls;
    bool use_status = false;
    LifeStatus status = LifeStatus::Active;
    bool use_min = false;
    i64 min_score = 0;
    bool use_max = false;
    i64 max_hp = 0;
    if (values.count("class") != 0) {
        cls = lex_normalized(values.at("class"));
        if (find(kClasses.begin(), kClasses.end(), cls) == kClasses.end()) {
            return "ERR CLASS";
        }
    }
    if (values.count("status") != 0) {
        use_status = dom_parse_status(lex_normalized(values.at("status")), status);
        if (!use_status) {
            return "ERR STATUS";
        }
    }
    if (values.count("min_score") != 0) {
        if (!lex_to_int(values.at("min_score"), 0, kPairLimit, min_score)) {
            return "ERR ARGS";
        }
        use_min = true;
    }
    if (values.count("max_hp") != 0) {
        if (!lex_to_int(values.at("max_hp"), 0, 9999, max_hp)) {
            return "ERR ARGS";
        }
        use_max = true;
    }
    vector<Hero> selected = srch_matching(registry_.ordered(), cls, use_status, status,
                                          use_min, min_score, use_max, max_hp);
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(selected.size()));
    if (selected.empty()) {
        lines.push_back("EMPTY");
    } else {
        for (const Hero &hero : selected) {
            lines.push_back(met_hero(hero));
        }
    }
    return join_lines(lines);
}

string DungeonCli::do_leaderboard(const vector<string> &args) {
    const vector<string> allowed = {"top", "sort"};
    Values values;
    if (!lex_unpack(args, allowed, {"top"}, values)) {
        return "ERR SYNTAX";
    }
    i64 top = 0;
    if (!lex_to_int(values.at("top"), 1, 100, top)) {
        return "ERR ARGS";
    }
    string field = values.count("sort") != 0 ? lex_normalized(values.at("sort")) : "score";
    if (find(kSorts.begin(), kSorts.end(), field) == kSorts.end()) {
        return "ERR ARGS";
    }
    vector<Hero> ranked = srch_leaderboard(registry_.ordered(), top, field);
    vector<string> lines;
    lines.push_back("LEADERBOARD n=" + to_string(ranked.size()) + " sort=" + field);
    if (ranked.empty()) {
        lines.push_back("EMPTY");
    } else {
        for (size_t index = 0; index < ranked.size(); index += 1) {
            lines.push_back(met_rank(static_cast<i64>(index + 1), ranked[index]));
        }
    }
    return join_lines(lines);
}

string DungeonCli::do_report(const vector<string> &args) {
    const vector<string> allowed = {"hero"};
    Values values;
    if (!lex_unpack(args, allowed, allowed, values)) {
        return "ERR SYNTAX";
    }
    Hero hero;
    if (!registry_.find(values.at("hero"), hero)) {
        return "ERR NOTFOUND";
    }
    Stats stats = met_calculate(registry_.ordered());
    return met_report(hero) + "\n" + met_stats(stats);
}

pair<string, bool> DungeonCli::handle(const string &line) {
    if (line.find_first_not_of(" \t\r\n\v\f") == string::npos) {
        return {"", false};
    }
    vector<string> tokens;
    if (!lex_tokenize(line, tokens)) {
        return {"ERR SYNTAX", false};
    }
    string command = lex_command(kCommands, tokens);
    if (command.empty()) {
        return {"ERR CMD", false};
    }
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX", false};
        }
        return {"BYE", true};
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") {
        return {do_register(args), false};
    }
    if (command == "ACT") {
        return {do_act(args), false};
    }
    if (command == "ROLLBACK") {
        return {do_rollback(args), false};
    }
    if (command == "FILTER") {
        return {do_filter(args), false};
    }
    if (command == "LEADERBOARD") {
        return {do_leaderboard(args), false};
    }
    return {do_report(args), false};
}

int main() {
    DungeonCli cli;
    string line;
    while (getline(cin, line)) {
        pair<string, bool> result = cli.handle(line);
        if (!result.first.empty()) {
            cout << result.first << '\n';
        }
        if (result.second) {
            break;
        }
    }
    return 0;
}
