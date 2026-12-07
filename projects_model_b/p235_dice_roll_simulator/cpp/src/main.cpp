#include "common.hpp"

using namespace std;
using namespace engine;

struct Outcome {
    vector<string> lines;
    bool stop;
};

static const map<string, pair<i64, i64>> REPORT_SPEC = {
    {"k", make_pair(static_cast<i64>(1), static_cast<i64>(10))},
    {"min", make_pair(static_cast<i64>(0), static_cast<i64>(10000))},
};

static vector<string> renderStats(const Engine &engine, const vector<Token> &args) {
    vector<string> lines;
    if (!engine.ready) {
        lines.push_back("ERR STATE");
        return lines;
    }
    Status status = Status::Ok;
    if (!rejectKeys(args, vector<string>(), status)) {
        lines.push_back(statusError(status));
        return lines;
    }
    if (engine.registry.size() == 0) {
        lines.push_back("ERR EMPTY");
        return lines;
    }
    lines.push_back(formatStats(computeStats(engine.registry.sums())));
    return lines;
}

static vector<string> renderReport(const Engine &engine, const vector<Token> &args) {
    vector<string> lines;
    if (!engine.ready) {
        lines.push_back("ERR STATE");
        return lines;
    }
    map<string, i64> defaults = {{"k", 3}, {"min", 0}};
    map<string, i64> values;
    Status status = Status::Ok;
    if (!collect(args, REPORT_SPEC, defaults, values, status)) {
        lines.push_back(statusError(status));
        return lines;
    }
    vector<Roll> records = filterBySum(engine.registry.all(), values["min"], 10000);
    if (records.empty()) {
        lines.push_back("ERR EMPTY");
        return lines;
    }
    return leaderboard(records, values["k"]);
}

static Outcome dispatch(Engine &engine, const Command &command) {
    const string &name = command.name;
    if (name == "EXIT" || name == "QUIT") {
        if (!command.args.empty()) {
            return Outcome{{"ERR ARG"}, false};
        }
        return Outcome{{"BYE"}, true};
    }
    if (name == "STATS") {
        return Outcome{renderStats(engine, command.args), false};
    }
    if (name == "REPORT") {
        return Outcome{renderReport(engine, command.args), false};
    }
    vector<string> lines;
    Status status = Status::Ok;
    if (name == "INIT") {
        status = engine.init(command.args, lines);
    } else if (name == "ROLL") {
        status = engine.roll(command.args, lines);
    } else if (name == "EVAL") {
        status = engine.evaluate(command.args, lines);
    } else if (name == "UNDO") {
        status = engine.undo(command.args, lines);
    } else {
        return Outcome{{"ERR SYNTAX"}, false};
    }
    if (status != Status::Ok) {
        return Outcome{{statusError(status)}, false};
    }
    return Outcome{lines, false};
}

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n\v\f") == string::npos) {
            continue;
        }
        Status status = Status::Ok;
        Command command = tokenize(line, status);
        if (status != Status::Ok) {
            cout << statusError(status) << "\n";
            continue;
        }
        Outcome outcome = dispatch(engine, command);
        for (size_t i = 0; i < outcome.lines.size(); ++i) {
            cout << outcome.lines[i] << "\n";
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
