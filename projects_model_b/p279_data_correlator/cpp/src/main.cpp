#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

static vector<string> registerCommand(const ParsedCommand &command,
                                      OperationEngine &engine) {
    rejectUnknown(command, {"id", "name", "group"});
    string ident = decodeId(requireArg(command, "id"));
    string name = decodeName(requireArg(command, "name"));
    string group = hasArg(command, "group") ? decodeGroup(command.args.at("group")) : "X";
    return {engine.registerSeries(ident, name, group)};
}

static vector<string> appendCommand(const ParsedCommand &command,
                                    OperationEngine &engine) {
    rejectUnknown(command, {"id", "value"});
    string ident = decodeId(requireArg(command, "id"));
    i64 value = decodeInt(requireArg(command, "value"), -1000, 1000);
    return {engine.appendValue(ident, value)};
}

static vector<string> updateCommand(const ParsedCommand &command,
                                    OperationEngine &engine) {
    rejectUnknown(command, {"id", "index", "value"});
    string ident = decodeId(requireArg(command, "id"));
    i64 index = decodeInt(requireArg(command, "index"), 0, 63);
    i64 value = decodeInt(requireArg(command, "value"), -1000, 1000);
    return {engine.updateValue(ident, index, value)};
}

static vector<string> removeCommand(const ParsedCommand &command,
                                    OperationEngine &engine) {
    rejectUnknown(command, {"id"});
    return {engine.removeSeries(decodeId(requireArg(command, "id")))};
}

static vector<string> rollbackCommand(const ParsedCommand &command,
                                      OperationEngine &engine) {
    rejectUnknown(command, {"steps"});
    i64 steps = optionalInt(command, "steps", 1, 1, 8);
    return {engine.rollback(steps)};
}

static vector<string> correlateCommand(const ParsedCommand &command,
                                       OperationEngine &engine) {
    rejectUnknown(command, {"a", "b", "method"});
    const Series *left = engine.find(decodeId(requireArg(command, "a")));
    const Series *right = engine.find(decodeId(requireArg(command, "b")));
    string method = decodeMethod(requireArg(command, "method"));
    if (left == nullptr || right == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    if (left->ident == right->ident) {
        throw ProtocolError("SELF");
    }
    i64 coeff = correlateBasis(left->samples, right->samples, method);
    return {formatCorrelation(*left, *right, method, coeff)};
}

static vector<string> rankCommand(const ParsedCommand &command,
                                  OperationEngine &engine) {
    rejectUnknown(command, {"anchor", "method", "top", "group"});
    const Series *anchor = engine.find(decodeId(requireArg(command, "anchor")));
    string method = decodeMethod(requireArg(command, "method"));
    i64 top = decodeInt(requireArg(command, "top"), 1, 10);
    string group;
    string *groupPointer = nullptr;
    if (hasArg(command, "group")) {
        group = decodeGroup(command.args.at("group"));
        groupPointer = &group;
    }
    if (anchor == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    RankResult result = rankCandidates(engine, *anchor, method, top, groupPointer);
    if (result.status == Status::Empty) {
        throw ProtocolError("EMPTY");
    }
    return renderRankings(*anchor, method, result.rows);
}

static vector<string> reportCommand(const ParsedCommand &command,
                                    OperationEngine &engine) {
    rejectUnknown(command, {"id"});
    const Series *series = engine.find(decodeId(requireArg(command, "id")));
    if (series == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    return {formatReport(*series)};
}

static vector<string> dispatch(const ParsedCommand &command,
                               OperationEngine &engine) {
    if (command.verb == "REGISTER") {
        return registerCommand(command, engine);
    }
    if (command.verb == "APPEND") {
        return appendCommand(command, engine);
    }
    if (command.verb == "UPDATE") {
        return updateCommand(command, engine);
    }
    if (command.verb == "REMOVE") {
        return removeCommand(command, engine);
    }
    if (command.verb == "ROLLBACK") {
        return rollbackCommand(command, engine);
    }
    if (command.verb == "CORRELATE") {
        return correlateCommand(command, engine);
    }
    if (command.verb == "RANK") {
        return rankCommand(command, engine);
    }
    if (command.verb == "REPORT") {
        return reportCommand(command, engine);
    }
    throw ProtocolError("CMD");
}

static bool blankLine(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

int main() {
    Repository repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        if (blankLine(line)) {
            continue;
        }
        try {
            ParsedCommand command = tokenize(line);
            if (command.verb == "EXIT" || command.verb == "QUIT") {
                break;
            }
            vector<string> lines = dispatch(command, engine);
            for (const string &item : lines) {
                cout << item << "\n";
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
