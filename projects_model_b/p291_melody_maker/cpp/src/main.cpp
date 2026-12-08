#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool dispatch(OperationEngine& engine, const string& command, const Args& args,
              vector<string>& lines) {
    if (command == "EXIT") return false;
    if (command == "REGISTER") lines = engine.register_track(args);
    else if (command == "APPEND") lines = engine.append_note(args);
    else if (command == "UPDATE") lines = engine.update_note(args);
    else if (command == "REMOVE") lines = engine.remove_notes(args);
    else if (command == "ROLLBACK") lines = engine.rollback_track(args);
    else if (command == "QUERY") lines = query_tracks(args, engine.repository().ordered());
    else if (command == "LEADERBOARD") lines = leaderboard(args, engine.repository().ordered());
    else if (command == "REPORT") {
        if (!has_key(args, "id")) throw Fault{"SYNTAX"};
        const Track *track = require_track(engine.repository(), args.at("id"));
        lines = {report_track(*track)};
    } else {
        throw Fault{"CMD"};
    }
    return true;
}

void handle_line(OperationEngine& engine, const string& line, vector<string>& lines) {
    try {
        Decoded decoded = split_line(line);
        Args args = decode_fields(decoded.fields);
        if (!dispatch(engine, decoded.command, args, lines)) {
            lines.clear();
            lines.push_back("\x01STOP");
        }
    } catch (const Fault& fault) {
        lines = {"ERR " + fault.code};
    } catch (const exception&) {
        lines = {"ERR ARG"};
    }
}

void session_loop() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        vector<string> lines;
        handle_line(engine, line, lines);
        bool stop = !lines.empty() && lines[0] == "\x01STOP";
        if (stop) break;
        for (const string& rendered : lines) cout << rendered << "\n";
    }
}

}  // namespace engine

int main() {
    engine::session_loop();
    return 0;
}
