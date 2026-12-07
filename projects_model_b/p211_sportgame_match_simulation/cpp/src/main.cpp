#include "common.hpp"

using namespace std;

namespace engine {

Cli::Cli() : engine_(journal_) {}

vector<string> Cli::handle_init(const Request& request) {
    if (!only_keys(request, {"id", "home", "away", "venue", "weather", "seed"})) {
        return {"ERR SYNTAX"};
    }
    if (!has_keys(request, {"id", "home", "away", "venue", "weather", "seed"})) {
        return {"ERR ARG"};
    }
    string mid;
    if (!parse_id(request.params.at("id"), mid) ||
        !is_name(request.params.at("home")) ||
        !is_name(request.params.at("away"))) {
        return {"ERR ARG"};
    }
    const string& venue = request.params.at("venue");
    const string& weather = request.params.at("weather");
    if (!valid_venue(venue) || !valid_weather(weather)) {
        return {"ERR ARG"};
    }
    i64 seed = 0;
    if (!parse_int(request.params.at("seed"), -MAX_SEED, MAX_SEED, seed)) {
        return {"ERR ARG"};
    }
    if (registry_.contains(mid)) {
        return {"ERR DUP"};
    }
    Match match = make_match(mid, request.params.at("home"), request.params.at("away"),
                             venue, weather, seed);
    registry_.add(match);
    journal_.push(mid, make_snapshot(match));
    ostringstream out;
    out << "OK INIT " << mid
        << " home=" << match.home
        << " away=" << match.away
        << " venue=" << match.venue
        << " weather=" << match.weather
        << " seed=" << match.seed;
    return {out.str()};
}

vector<string> Cli::handle_act(const Request& request) {
    if (!only_keys(request, {"id", "side", "type"})) {
        return {"ERR SYNTAX"};
    }
    if (!has_keys(request, {"id", "side", "type"})) {
        return {"ERR ARG"};
    }
    string mid;
    if (!parse_id(request.params.at("id"), mid)) {
        return {"ERR ARG"};
    }
    Match* match = registry_.get(mid);
    if (match == nullptr) {
        return {"ERR NOTFOUND"};
    }
    int side = side_index(request.params.at("side"));
    int kind = type_index(request.params.at("type"));
    if (side < 0 || kind < 0) {
        return {"ERR ARG"};
    }
    string result = engine_.resolve(*match, side, kind);
    ostringstream out;
    out << "OK ACT " << mid
        << " t=" << match->tick
        << " side=" << request.params.at("side")
        << " type=" << request.params.at("type")
        << " result=" << result
        << " score=" << match->score[0] << "-" << match->score[1];
    return {out.str()};
}

vector<string> Cli::handle_undo(const Request& request) {
    if (!only_keys(request, {"id", "count"})) {
        return {"ERR SYNTAX"};
    }
    if (!has_keys(request, {"id"})) {
        return {"ERR ARG"};
    }
    string mid;
    if (!parse_id(request.params.at("id"), mid)) {
        return {"ERR ARG"};
    }
    Match* match = registry_.get(mid);
    if (match == nullptr) {
        return {"ERR NOTFOUND"};
    }
    i64 count = 1;
    if (request.params.find("count") != request.params.end()) {
        if (!parse_int(request.params.at("count"), 1, MAX_UNDO, count)) {
            return {"ERR ARG"};
        }
    }
    size_t applied = engine_.undo(*match, static_cast<size_t>(count));
    if (applied == 0) {
        return {"ERR EMPTY"};
    }
    ostringstream out;
    out << "OK UNDO " << mid
        << " t=" << match->tick
        << " undone=" << applied
        << " score=" << match->score[0] << "-" << match->score[1];
    return {out.str()};
}

vector<string> Cli::handle_lookup(const Request& request, bool score) {
    if (!only_keys(request, {"id"})) {
        return {"ERR SYNTAX"};
    }
    if (!has_keys(request, {"id"})) {
        return {"ERR ARG"};
    }
    string mid;
    if (!parse_id(request.params.at("id"), mid)) {
        return {"ERR ARG"};
    }
    const Match* match = registry_.get(mid);
    if (match == nullptr) {
        return {"ERR NOTFOUND"};
    }
    return {score ? format_score(*match) : format_state(*match)};
}

vector<string> Cli::handle_board(const Request& request) {
    if (!only_keys(request, {"sort", "limit"})) {
        return {"ERR SYNTAX"};
    }
    string key = "pts";
    if (request.params.find("sort") != request.params.end()) {
        key = request.params.at("sort");
    }
    if (!valid_sort_key(key)) {
        return {"ERR ARG"};
    }
    i64 limit = 3;
    if (request.params.find("limit") != request.params.end()) {
        if (!parse_int(request.params.at("limit"), 1, MAX_LIMIT, limit)) {
            return {"ERR ARG"};
        }
    }
    return leaderboard_lines(registry_.ordered(), key, static_cast<size_t>(limit));
}

void Cli::dispatch(const string& line, vector<string>& lines, bool& stop) {
    lines.clear();
    stop = false;
    Request request;
    if (!parse_request(line, request)) {
        lines.push_back("ERR SYNTAX");
        return;
    }
    if (request.command == "EXIT" || request.command == "QUIT") {
        stop = true;
        return;
    }
    if (request.command == "INIT") {
        lines = handle_init(request);
    } else if (request.command == "ACT") {
        lines = handle_act(request);
    } else if (request.command == "UNDO") {
        lines = handle_undo(request);
    } else if (request.command == "STATE") {
        lines = handle_lookup(request, false);
    } else if (request.command == "SCORE") {
        lines = handle_lookup(request, true);
    } else if (request.command == "LEADERBOARD") {
        lines = handle_board(request);
    } else {
        lines.push_back("ERR SYNTAX");
    }
}

int Cli::run() {
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (char ch : line) {
            if (!isspace(static_cast<unsigned char>(ch))) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        vector<string> outputs;
        bool stop = false;
        try {
            dispatch(line, outputs, stop);
        } catch (...) {
            outputs.assign(1, "ERR ARG");
            stop = false;
        }
        for (const string& out : outputs) {
            cout << out << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

}  // namespace engine

int main(void) {
    engine::Cli cli;
    return cli.run();
}
