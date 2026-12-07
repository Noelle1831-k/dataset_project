#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

struct RouteResult {
    vector<string> lines;
    bool stop = false;
};

static string value_of(const ParsedLine& parsed, const string& key) {
    for (const auto& pair : parsed.pairs) {
        if (pair.first == key) return pair.second;
    }
    return "";
}

static string error_text(Status status) {
    switch (status) {
        case Status::BadArg: return "ERR ARG";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Empty: return "ERR EMPTY";
        case Status::Exists: return "ERR EXISTS";
        case Status::Full: return "ERR FULL";
        default: return "ERR INTERNAL";
    }
}

static RouteResult route(const string& line, Registry& registry, JournalLog& log) {
    RouteResult result;
    const vector<string> tokens = split_line(line);
    if (tokens.empty()) return result;
    string command = tokens[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (command == "EXIT" || command == "QUIT") {
        result.stop = true;
        return result;
    }
    const ParsedLine parsed = parse_pairs(vector<string>(tokens.begin() + 1, tokens.end()));
    if (!parsed.ok) {
        result.lines.push_back("ERR SYNTAX");
        return result;
    }
    if (command == "CREATE") {
        if (!require_keys(parsed, {"event", "capacity"})) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const string id = value_of(parsed, "event");
        const optional<i64> capacity = parse_integer(value_of(parsed, "capacity"), 1, 100000);
        if (!valid_id(id) || !capacity.has_value()) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        Mutation mutation = create_event(registry, id, *capacity);
        if (mutation.status != Status::Ok) {
            result.lines.push_back(error_text(mutation.status));
            return result;
        }
        log.discard(id);
        log.record(id, nullopt);
        result.lines.push_back("OK event=" + id + " capacity=" + to_string(*capacity));
    } else if (command == "RSVP") {
        if (!require_keys(parsed, {"event", "guest", "status"})) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const string id = value_of(parsed, "event");
        const string guest = value_of(parsed, "guest");
        const string status = value_of(parsed, "status");
        if (!valid_id(id) || !valid_id(guest) || !valid_status(status)) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        Mutation mutation = apply_rsvp(registry, id, guest, status);
        if (mutation.status != Status::Ok) {
            result.lines.push_back(error_text(mutation.status));
            return result;
        }
        log.record(id, mutation.snapshot);
        result.lines.push_back("OK event=" + id + " guest=" + guest + " status=" + status);
    } else if (command == "CANCEL") {
        if (!require_keys(parsed, {"event", "guest"}) || !valid_id(value_of(parsed, "event")) ||
            !valid_id(value_of(parsed, "guest"))) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const string id = value_of(parsed, "event");
        const string guest = value_of(parsed, "guest");
        Mutation mutation = cancel_rsvp(registry, id, guest);
        if (mutation.status != Status::Ok) {
            result.lines.push_back(error_text(mutation.status));
            return result;
        }
        log.record(id, mutation.snapshot);
        result.lines.push_back("OK event=" + id + " guest=" + guest);
    } else if (command == "ROLLBACK") {
        if (!require_keys(parsed, {"event", "steps"})) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const string id = value_of(parsed, "event");
        const optional<i64> steps = parse_integer(value_of(parsed, "steps"), 1, 200);
        if (!valid_id(id) || !steps.has_value()) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const auto rolled = log.rollback(registry, id, static_cast<int>(*steps));
        if (rolled.first != Status::Ok) {
            result.lines.push_back(error_text(rolled.first));
            return result;
        }
        result.lines.push_back("OK event=" + id + " count=" + to_string(rolled.second));
    } else if (command == "FILTER") {
        if (!require_keys(parsed, {"event", "status"}) || !valid_id(value_of(parsed, "event")) ||
            !valid_status(value_of(parsed, "status"))) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const string id = value_of(parsed, "event");
        const string status = value_of(parsed, "status");
        const auto found = filter_reservations(registry, id, status);
        if (found.first != Status::Ok) {
            result.lines.push_back(error_text(found.first));
        } else if (found.second.empty()) {
            result.lines.push_back("OK count=0");
        } else {
            for (const string& guest : found.second) {
                result.lines.push_back("guest=" + guest + " status=" + status);
            }
        }
    } else if (command == "REPORT") {
        if (!require_keys(parsed, {"event"}) || !valid_id(value_of(parsed, "event"))) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const Event* event = registry.get(value_of(parsed, "event"));
        if (event == nullptr) {
            result.lines.push_back("ERR NOT_FOUND");
        } else {
            result.lines.push_back(format_report(event_report(*event)));
        }
    } else if (command == "LEADERBOARD") {
        if (!require_keys(parsed, {})) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const vector<Row> rows = leaderboard(registry);
        if (rows.empty()) {
            result.lines.push_back("ERR EMPTY");
        } else {
            for (size_t index = 0; index < rows.size(); ++index) {
                result.lines.push_back(format_rank(index + 1, rows[index]));
            }
        }
    } else {
        result.lines.push_back("ERR COMMAND");
    }
    return result;
}

int main() {
    Registry registry;
    JournalLog log;
    string line;
    while (getline(cin, line)) {
        RouteResult result;
        try {
            result = route(line, registry, log);
        } catch (...) {
            result.lines = {"ERR INTERNAL"};
        }
        for (const string& output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
