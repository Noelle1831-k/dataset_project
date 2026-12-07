#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome failure(const string& error) {
    return Outcome{false, {}, error};
}

Outcome handleFilter(const OperationEngine& engine, const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"kind", "status", "min_risk", "max_risk"});
    if (!error.empty()) {
        return failure(error);
    }
    string kind;
    string status;
    bool has_min = false;
    bool has_max = false;
    i64 minimum = 0;
    i64 maximum = 0;
    if (pairs.count("kind") > 0) {
        kind = normalizeKind(pairs.at("kind"));
        if (kind.empty()) {
            return failure("VALUE");
        }
    }
    if (pairs.count("status") > 0) {
        status = parseStatus(pairs.at("status"));
        if (status.empty()) {
            return failure("VALUE");
        }
    }
    for (const string& key : {"min_risk", "max_risk"}) {
        if (pairs.count(key) == 0) {
            continue;
        }
        ParseInt decoded = parseIntValue(pairs.at(key));
        if (!decoded.ok) {
            return failure(decoded.error);
        }
        if (decoded.value < 0 || decoded.value > 10000) {
            return failure("RANGE");
        }
        if (key == "min_risk") {
            minimum = decoded.value;
            has_min = true;
        } else {
            maximum = decoded.value;
            has_max = true;
        }
    }
    if (has_min && has_max && minimum > maximum) {
        return failure("RANGE");
    }
    vector<Asset> matches = filterAssets(engine.registry(), kind, status,
                                         has_min, minimum, has_max, maximum);
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(matches.size()));
    for (const Asset& asset : matches) {
        lines.push_back(formatAsset(asset));
    }
    return Outcome{true, lines, ""};
}

Outcome handleLeaderboard(const OperationEngine& engine, const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"k"});
    if (!error.empty()) {
        return failure(error);
    }
    ParseInt limit = parseBounded(pairs, "k", 1, 10, true, 3);
    if (!limit.ok) {
        return failure(limit.error);
    }
    if (engine.registry().size() == 0) {
        return failure("EMPTY");
    }
    vector<Asset> ranked = leaderboardAssets(engine.registry(), limit.value);
    vector<string> lines;
    lines.push_back("LEADERBOARD k=" + to_string(limit.value));
    i64 rank = 1;
    for (const Asset& asset : ranked) {
        lines.push_back(formatRank(rank, asset));
        rank += 1;
    }
    return Outcome{true, lines, ""};
}

Outcome handleReport(const OperationEngine& engine, const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    if (pairs.count("id") == 0) {
        Summary values = summaryOf(engine.registry());
        return Outcome{true, {formatSummary(values)}, ""};
    }
    ParseText id = parseIdValue(pairs.at("id"));
    if (!id.ok) {
        return failure(id.error);
    }
    const Asset* asset = engine.registry().get(id.value);
    if (asset == nullptr) {
        return failure("NOTFOUND");
    }
    return Outcome{true, {formatReport(*asset)}, ""};
}

Outcome dispatch(const string& command, const KeyMap& pairs, OperationEngine& operations) {
    if (command == "REGISTER") {
        return operations.registerAsset(pairs);
    }
    if (command == "UPDATE") {
        return operations.updateAsset(pairs);
    }
    if (command == "REMOVE") {
        return operations.removeAsset(pairs);
    }
    if (command == "FILTER") {
        return handleFilter(operations, pairs);
    }
    if (command == "LEADERBOARD") {
        return handleLeaderboard(operations, pairs);
    }
    if (command == "REPORT") {
        return handleReport(operations, pairs);
    }
    if (command == "ROLLBACK") {
        return operations.rollback(pairs);
    }
    return failure("CMD");
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }
        LineInput parsed = tokenizeLine(line);
        if (!parsed.ok) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.pairs.empty()) {
                cout << "ERR FIELD\n";
                continue;
            }
            break;
        }
        Outcome result;
        try {
            result = dispatch(parsed.command, parsed.pairs, operations);
        } catch (...) {
            result = failure("INTERNAL");
        }
        if (!result.ok) {
            cout << "ERR " << result.error << '\n';
            continue;
        }
        for (const string& output : result.lines) {
            cout << output << '\n';
        }
    }
    return 0;
}
