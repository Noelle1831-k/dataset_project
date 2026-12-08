#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string errorCode(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE_ID";
        case Status::Overflow: return "STAT_OVERFLOW";
        case Status::Range: return "ROLLBACK_RANGE";
        case Status::BadRange: return "BAD_RANGE";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
        case Status::Empty: return "EMPTY";
        case Status::Ok: break;
    }
    return "BAD_ARG";
}

Status dispatch(const ParsedLine& parsed, OperationEngine& operations,
                Registry& registry) {
    const string& command = parsed.command;
    vector<string> lines;
    Status status = Status::UnknownCmd;
    if (command == "REGISTER") {
        status = operations.registerPlayer(parsed, &lines);
    } else if (command == "UPDATE") {
        status = operations.updatePlayer(parsed, &lines);
    } else if (command == "RECORD") {
        status = operations.recordStats(parsed, &lines);
    } else if (command == "REMOVE") {
        status = operations.removePlayer(parsed, &lines);
    } else if (command == "ROLLBACK") {
        status = operations.rollback(parsed, &lines);
    } else if (command == "FILTER") {
        FilterResult result;
        status = searchFilter(registry.allPlayers(), parsed, &result);
        if (status == Status::Ok) {
            lines.push_back("OK FILTER matched=" + to_string(result.matched.size()) +
                            " shown=" + to_string(result.shown.size()));
            for (Player* player : result.shown) {
                lines.push_back(metricsFormatPlayer(*player));
            }
            lines.push_back(metricsFormatSummary(metricsSummarize(result.matched)));
        }
    } else if (command == "LEADERBOARD") {
        LeaderResult result;
        status = searchLeaderboard(registry.allPlayers(), parsed, &result);
        if (status == Status::Ok) {
            lines.push_back("OK LEADERBOARD metric=" + result.metric + " count=" +
                            to_string(result.shown.size()));
            int rank = 1;
            for (Player* player : result.shown) {
                lines.push_back(metricsFormatRank(rank, *player, result.metric));
                ++rank;
            }
            lines.push_back(metricsFormatSummary(metricsSummarize(result.pool)));
        }
    }
    if (status != Status::Ok) {
        cout << "ERR " << errorCode(status) << '\n';
        return status;
    }
    for (const string& line : lines) {
        cout << line << '\n';
    }
    return Status::Ok;
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        ParsedLine parsed;
        Status status = lexParse(raw, &parsed);
        if (status != Status::Ok) {
            cout << "ERR " << errorCode(status) << '\n';
            continue;
        }
        if (parsed.command.empty()) {
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            break;
        }
        dispatch(parsed, operations, registry);
    }
    return 0;
}
