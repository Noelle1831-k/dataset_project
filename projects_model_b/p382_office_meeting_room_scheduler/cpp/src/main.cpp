#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static Status handleFind(const Registry &registry, const ParsedLine &parsed,
                         vector<string> &lines) {
    // Decode every query field before invoking the filtered search.
    Status status = requireKeys(parsed, {"start", "duration", "seats"}, {"floor"});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const i64 start = decodeInt(parsed.args.at("start"), status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 duration = decodeInt(parsed.args.at("duration"), status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 seats = decodeInt(parsed.args.at("seats"), status);
    if (status != Status::Ok) {
        return status;
    }
    status = validateWindow(start, duration, true, seats);
    if (status != Status::Ok) {
        return status;
    }
    bool hasFloor = parsed.args.count("floor") != 0;
    i64 floor = 0;
    if (hasFloor) {
        floor = decodeInt(parsed.args.at("floor"), status);
        if (status != Status::Ok) {
            return status;
        }
    }
    vector<Room> rooms;
    status = availableRooms(registry, start, duration, seats, hasFloor, floor, rooms);
    if (status != Status::Ok) {
        return status;
    }
    lines.push_back("OK FIND count=" + std::to_string(rooms.size()));
    for (const Room &room : rooms) {
        lines.push_back(renderFindRow(room));
    }
    return Status::Ok;
}

static Status handleInspect(const Registry &registry, const ParsedLine &parsed,
                            vector<string> &lines) {
    // A read-only branch validates the identifier and formats a metrics rollup.
    Status status = requireKeys(parsed, {"room"}, {});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const string roomId = decodeId(parsed.args.at("room"), 12, status);
    if (status != Status::Ok) {
        return status;
    }
    RoomMetrics metrics;
    status = roomMetrics(registry, roomId, metrics);
    if (status != Status::Ok) {
        return status;
    }
    lines.push_back(renderRoom(metrics));
    return Status::Ok;
}

static Status handleLeaderboard(const Registry &registry, const ParsedLine &parsed,
                                vector<string> &lines) {
    // Defaults are applied after syntax checks, before ranking validation.
    Status status = requireKeys(parsed, {"k"}, {"from", "to"});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const i64 limit = decodeInt(parsed.args.at("k"), status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 from = parsed.args.count("from") != 0
                         ? decodeInt(parsed.args.at("from"), status)
                         : 0;
    if (status != Status::Ok) {
        return status;
    }
    const i64 to = parsed.args.count("to") != 0
                       ? decodeInt(parsed.args.at("to"), status)
                       : WEEK_MINUTES;
    if (status != Status::Ok) {
        return status;
    }
    vector<RankRow> rows;
    status = leaderboardRows(registry, limit, from, to, rows);
    if (status != Status::Ok) {
        return status;
    }
    lines.push_back("OK LEADERBOARD n=" + std::to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(renderRank(static_cast<i64>(index + 1), rows[index]));
    }
    return Status::Ok;
}

static Status dispatch(Registry &registry, OperationEngine &operation,
                       const string &line, vector<string> &lines, bool &stop) {
    // The table router keeps protocol branching separate from domain algorithms.
    ParsedLine parsed;
    bool blank = false;
    Status status = parseLine(line, parsed, blank);
    if (status != Status::Ok || blank) {
        return status;
    }
    stop = false;
    const string &command = parsed.command;
    if (command == "EXIT" || command == "QUIT") {
        if (!parsed.args.empty()) {
            return Status::Syntax;
        }
        stop = true;
        return Status::Ok;
    }
    if (command == "ADD_ROOM") {
        return operation.addRoom(parsed, lines);
    }
    if (command == "BOOK") {
        return operation.book(parsed, lines);
    }
    if (command == "CANCEL") {
        return operation.cancel(parsed, lines);
    }
    if (command == "ROLLBACK") {
        return operation.rollback(parsed, lines);
    }
    if (command == "FIND") {
        return handleFind(registry, parsed, lines);
    }
    if (command == "INSPECT") {
        return handleInspect(registry, parsed, lines);
    }
    if (command == "LEADERBOARD") {
        return handleLeaderboard(registry, parsed, lines);
    }
    return Status::Unknown;
}

} // namespace engine

int main() {
    // The loop emits one response block per command and keeps all ERR recoverable.
    Registry registry;
    Journal journal;
    OperationEngine operation(registry, journal);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> lines;
        bool stop = false;
        const Status status = dispatch(registry, operation, line, lines, stop);
        if (status != Status::Ok) {
            std::cout << renderError(status) << '\n';
            continue;
        }
        for (const std::string &output : lines) {
            std::cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
