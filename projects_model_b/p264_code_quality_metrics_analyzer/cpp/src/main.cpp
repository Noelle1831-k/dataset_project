#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> errorLine(Status status) {
    return {statusCode(status)};
}

vector<string> renderOutcome(const Outcome& outcome) {
    if (outcome.status != Status::Ok) return errorLine(outcome.status);
    return outcome.lines;
}

bool knownField(const string& fieldName) {
    const vector<string>& fields = fieldNames();
    return find(fields.begin(), fields.end(), fieldName) != fields.end();
}

vector<string> handleRegister(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"id", "complexity", "duplication", "coverage", "style"}) ||
        !validId(line.args.at("id"))) {
        return errorLine(Status::BadArg);
    }
    vector<i64> values;
    for (const string& name : fieldNames()) {
        i64 value = 0;
        if (!parseInteger(line.args.at(name), value)) return errorLine(Status::BadValue);
        values.push_back(value);
    }
    for (size_t index = 0; index < fieldNames().size(); ++index) {
        if (!inBounds(fieldNames()[index], values[index])) return errorLine(Status::BadValue);
    }
    Project project{line.args.at("id"), values[0], values[1], values[2], values[3]};
    return renderOutcome(engineHandle.registerProject(project));
}

vector<string> handleUpdate(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"id", "field", "value"}) || !validId(line.args.at("id")) ||
        !knownField(line.args.at("field"))) {
        return errorLine(Status::BadArg);
    }
    i64 value = 0;
    const string& fieldName = line.args.at("field");
    if (!parseInteger(line.args.at("value"), value) || !inBounds(fieldName, value)) {
        return errorLine(Status::BadValue);
    }
    return renderOutcome(engineHandle.update(line.args.at("id"), fieldName, value));
}

vector<string> handleRemove(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"id"}) || !validId(line.args.at("id"))) {
        return errorLine(Status::BadArg);
    }
    return renderOutcome(engineHandle.remove(line.args.at("id")));
}

vector<string> handleReport(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"id"}) || !validId(line.args.at("id"))) {
        return errorLine(Status::BadArg);
    }
    const Project* project = engineHandle.registry().get(line.args.at("id"));
    return project == nullptr ? errorLine(Status::NotFound) : vector<string>{reportLine(*project)};
}

vector<string> handleFilter(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"field", "min", "max"}) || !knownField(line.args.at("field"))) {
        return errorLine(Status::BadArg);
    }
    i64 minimum = 0;
    i64 maximum = 0;
    if (!parseInteger(line.args.at("min"), minimum) ||
        !parseInteger(line.args.at("max"), maximum) || minimum > maximum) {
        return errorLine(Status::BadValue);
    }
    vector<Project> rows = filterProjects(engineHandle.registry().all(),
                                         line.args.at("field"), minimum, maximum);
    vector<string> output{"FILTER count=" + to_string(rows.size())};
    for (const Project& project : rows) output.push_back(projectLine(project));
    return output;
}

vector<string> handleLeaderboard(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"k"})) return errorLine(Status::BadArg);
    i64 count = 0;
    if (!parseInteger(line.args.at("k"), count) || count < 1 || count > 1000) {
        return errorLine(Status::BadValue);
    }
    vector<Project> rows = leaderboard(engineHandle.registry().all(), static_cast<int>(count));
    vector<string> output{"LEADERBOARD count=" + to_string(rows.size())};
    for (size_t index = 0; index < rows.size(); ++index) {
        output.push_back(rankLine(static_cast<int>(index + 1), rows[index]));
    }
    return output;
}

vector<string> handleRollback(const ParsedLine& line, OperationEngine& engineHandle) {
    if (!exactKeys(line, {"steps"})) return errorLine(Status::BadArg);
    i64 steps = 0;
    if (!parseInteger(line.args.at("steps"), steps) || steps < 1 || steps > 1000) {
        return errorLine(Status::BadValue);
    }
    return renderOutcome(engineHandle.rollback(static_cast<int>(steps)));
}

vector<string> route(const ParsedLine& line, OperationEngine& engineHandle) {
    if (line.command == "REGISTER") return handleRegister(line, engineHandle);
    if (line.command == "UPDATE") return handleUpdate(line, engineHandle);
    if (line.command == "REMOVE") return handleRemove(line, engineHandle);
    if (line.command == "REPORT") return handleReport(line, engineHandle);
    if (line.command == "FILTER") return handleFilter(line, engineHandle);
    if (line.command == "LEADERBOARD") return handleLeaderboard(line, engineHandle);
    if (line.command == "ROLLBACK") return handleRollback(line, engineHandle);
    return {"ERR UNKNOWN"};
}
} // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engineHandle(registry, journal);
    vector<string> output;
    string raw;
    while (getline(cin, raw)) {
        ParsedLine line = lexLine(raw);
        if (line.command.empty()) continue;
        if (line.command == "EXIT" || line.command == "QUIT") break;
        if (line.error) {
            output.push_back("ERR BAD_ARGS");
            continue;
        }
        vector<string> lines = route(line, engineHandle);
        output.insert(output.end(), lines.begin(), lines.end());
    }
    for (const string& line : output) cout << line << '\n';
    return 0;
}
