#include "common.hpp"

#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

vector<string> parse_board(const Options &options) {
    const vector<string> allowed = {"top", "car", "min"};
    for (const auto &entry : options) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw CommandError("ARG");
        }
    }
    i64 top = options.count("top") != 0 ? parse_integer(options.at("top"), 1, 100) : 10;
    i64 minimum = options.count("min") != 0
        ? parse_integer(options.at("min"), 0, 1000000000000LL) : 0;
    optional<string> car;
    if (options.count("car") != 0) {
        string decoded = options.at("car");
        for (char &ch : decoded) ch = static_cast<char>(toupper(ch));
        if (!is_car(decoded)) throw CommandError("RANGE");
        car = decoded;
    }
    return {to_string(top), car.value_or(""), to_string(minimum)};
}

vector<string> dispatch(const ParsedLine &line, Engine &engine) {
    const string &command = line.command;
    const Options &options = line.options;
    if (command == "REGISTER") return {engine.add_rival(options)};
    if (command == "RUN") return {engine.record_run(options)};
    if (command == "UPDATE") return {engine.update_rival(options)};
    if (command == "REMOVE") return {engine.remove_rival(options)};
    if (command == "ROLLBACK") return {engine.rollback(options)};
    if (command == "LEADERBOARD") {
        vector<string> args = parse_board(options);
        i64 top = stoll(args[0]);
        optional<string> car = args[1].empty() ? nullopt : optional<string>(args[1]);
        i64 minimum = stoll(args[2]);
        RankedRows ranked = rank_rivals(engine.registry.all(), top, car, minimum);
        return render_board(ranked.rows, ranked.eligible);
    }
    if (command == "STATS") {
        if (!options.empty()) throw CommandError("ARG");
        return {render_stats(evaluate_metrics(engine.registry))};
    }
    throw CommandError("UNKNOWN_COMMAND");
}

vector<string> execute(const string &line, Engine &engine) {
    try {
        ParsedLine parsed = parse_line(line);
        return dispatch(parsed, engine);
    } catch (const CommandError &error) {
        return {"ERR " + error.code()};
    } catch (const exception &) {
        return {"ERR INTERNAL"};
    }
}

} // namespace

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        line.erase(line.begin(), find_if(line.begin(), line.end(), [](unsigned char ch) {
            return !isspace(ch);
        }));
        line.erase(find_if(line.rbegin(), line.rend(), [](unsigned char ch) {
            return !isspace(ch);
        }).base(), line.end());
        if (line.empty()) continue;
        string upper = line;
        for (char &ch : upper) ch = static_cast<char>(toupper(ch));
        if (upper == "EXIT" || upper == "QUIT") break;
        for (const string &output : execute(line, engine)) cout << output << '\n';
    }
    return 0;
}
