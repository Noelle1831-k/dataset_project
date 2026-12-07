#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Outcome {
    vector<string> lines;
    bool stop = false;
};

string uppercase(string text) {
    for (char& character : text) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    return text;
}

Outcome handle_line(const string& line, OperationEngine& engine) {
    vector<string> tokens;
    if (!tokenize(line, tokens)) return Outcome{};
    const string command = uppercase(tokens[0]);
    const vector<string> arguments(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") return Outcome{{}, true};
    if (command == "REGISTER") return Outcome{engine.register_assets(arguments), false};
    if (command == "UPDATE") return Outcome{engine.update_asset(arguments), false};
    if (command == "REMOVE") return Outcome{engine.remove_asset(arguments), false};
    if (command == "ROLLBACK") return Outcome{engine.rollback(arguments), false};
    if (command == "FILTER") {
        Filter filter;
        string error;
        if (parse_filter(arguments, filter, error) != Status::Ok) {
            return Outcome{{error}, false};
        }
        return Outcome{render_elements(filter_items(engine.registry.all(), filter)), false};
    }
    if (command == "LEADERBOARD") {
        const vector<string> allowed = {"k"};
        Fields fields;
        string error;
        if (parse_fields(arguments, 0, allowed, fields, error) != Status::Ok
            || !has_field(fields, "k")) {
            return Outcome{{"ERR ARG"}, false};
        }
        string text;
        field_value(fields, "k", text);
        i64 limit = 0;
        if (parse_integer(text, 1, 1000000, limit, error) != Status::Ok) {
            return Outcome{{error}, false};
        }
        return Outcome{render_ranked(ranked_items(engine.registry.all(),
                                                  static_cast<int>(limit))), false};
    }
    if (command == "STATS") {
        if (!arguments.empty()) return Outcome{{"ERR ARG"}, false};
        return Outcome{render_stats(compute_stats(engine.registry.all())), false};
    }
    return Outcome{{"ERR ARG"}, false};
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        Outcome outcome = handle_line(line, engine);
        for (const string& output : outcome.lines) cout << output << '\n';
        if (outcome.stop) break;
    }
    return 0;
}
