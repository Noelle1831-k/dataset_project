#include "app.hpp"
#include <iostream>
using namespace std;

static void handleInit(const vector<string> &args, Mission &fresh, vector<string> &out, bool &replace) {
    replace = false;
    if (!argCount(args, 2)) {
        out.push_back("ERR ARGS");
        return;
    }
    int tiles = 0;
    int energy = 0;
    if (!boundedInt(args[0], 1, MAX_TILES, tiles) ||
        !boundedInt(args[1], 1, MAX_ENERGY, energy)) {
        out.push_back("ERR RANGE");
        return;
    }
    fresh = createMission(tiles, energy);
    replace = true;
    out.push_back("OK INIT tiles=" + to_string(tiles) + " energy=" + to_string(energy));
}

static void dispatch(Mission &mission, Journal &journal, const Command &cmd, vector<string> &out) {
    const string &verb = cmd.verb;
    if (verb == "SPAWN") {
        if (!argCount(cmd.args, 4)) {
            out.push_back("ERR ARGS");
            return;
        }
        if (!validId(cmd.args[0])) {
            out.push_back("ERR ARGS");
            return;
        }
        int pos = 0;
        int pri = 0;
        int armor = 0;
        if (!boundedInt(cmd.args[1], 0, MAX_TILES, pos) ||
            !boundedInt(cmd.args[2], 1, MAX_PRI, pri) ||
            !boundedInt(cmd.args[3], 0, MAX_ARMOR, armor)) {
            out.push_back("ERR RANGE");
            return;
        }
        recordFrame(journal, mission, "SPAWN");
        MutationResult res = spawnTarget(mission, cmd.args[0], pos, pri, armor);
        if (!res.ok) {
            discardFrame(journal);
            out.push_back(res.err);
            return;
        }
        out.push_back(res.line);
        return;
    }
    if (verb == "MOVE" || verb == "SNEAK") {
        if (!argCount(cmd.args, 1)) {
            out.push_back("ERR ARGS");
            return;
        }
        int steps = 0;
        if (!boundedInt(cmd.args[0], -MAX_STEPS, MAX_STEPS, steps)) {
            out.push_back("ERR RANGE");
            return;
        }
        recordFrame(journal, mission, verb);
        MutationResult res = advance(mission, steps, verb == "SNEAK");
        if (!res.ok) {
            discardFrame(journal);
            out.push_back(res.err);
            return;
        }
        out.push_back(res.line);
        return;
    }
    if (verb == "STRIKE") {
        if (!argCount(cmd.args, 1)) {
            out.push_back("ERR ARGS");
            return;
        }
        if (!validId(cmd.args[0])) {
            out.push_back("ERR ARGS");
            return;
        }
        recordFrame(journal, mission, "STRIKE");
        MutationResult res = strike(mission, cmd.args[0]);
        if (!res.ok) {
            discardFrame(journal);
            out.push_back(res.err);
            return;
        }
        out.push_back(res.line);
        return;
    }
    if (verb == "UNDO") {
        if (!argCount(cmd.args, 0)) {
            out.push_back("ERR ARGS");
            return;
        }
        string done;
        if (!rollback(journal, mission, done)) {
            out.push_back("ERR NO_UNDO");
            return;
        }
        out.push_back(undoLine(mission, done));
        return;
    }
    if (verb == "QUERY") {
        if (!argCount(cmd.args, 1)) {
            out.push_back("ERR ARGS");
            return;
        }
        string sub = cmd.args[0];
        for (size_t i = 0; i < sub.size(); i += 1) {
            if (sub[i] >= 'A' && sub[i] <= 'Z') {
                sub[i] = (char)(sub[i] - 'A' + 'a');
            }
        }
        vector<string> body;
        if (!dispatchQuery(mission, sub, body)) {
            out.push_back("ERR BAD_QUERY");
            return;
        }
        out.push_back("OK QUERY " + sub + " " + body[0]);
        for (size_t i = 1; i < body.size(); i += 1) {
            out.push_back(body[i]);
        }
        return;
    }
    if (verb == "RANK") {
        if (!argCount(cmd.args, 1)) {
            out.push_back("ERR ARGS");
            return;
        }
        int limit = 0;
        if (!boundedInt(cmd.args[0], 1, 1000, limit)) {
            out.push_back("ERR RANGE");
            return;
        }
        vector<string> body;
        rankLines(mission, limit, body);
        out.push_back("OK RANK " + body[0]);
        for (size_t i = 1; i < body.size(); i += 1) {
            out.push_back(body[i]);
        }
        return;
    }
    if (verb == "STATS") {
        out.push_back(argCount(cmd.args, 0) ? statsLine(mission) : "ERR ARGS");
        return;
    }
    if (verb == "STATE") {
        out.push_back(argCount(cmd.args, 0) ? stateLine(mission) : "ERR ARGS");
        return;
    }
    if (verb == "HISTORY") {
        out.push_back(argCount(cmd.args, 0) ? historyLine(journal) : "ERR ARGS");
        return;
    }
    if (verb == "BEST") {
        out.push_back(argCount(cmd.args, 0) ? rankSummary(mission) : "ERR ARGS");
        return;
    }
    out.push_back("ERR UNKNOWN");
}

int main(void) {
    Mission mission = createMission(1, 1);
    bool active = false;
    Journal journal;
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        Command cmd;
        if (!parseCmd(line, cmd)) {
            continue;
        }
        if (cmd.verb == "QUIT") {
            out.push_back("BYE");
            break;
        }
        if (cmd.verb == "INIT") {
            Mission fresh = createMission(1, 1);
            bool replace = false;
            handleInit(cmd.args, fresh, out, replace);
            if (replace) {
                mission = fresh;
                journal.frames.clear();
                active = true;
            }
            continue;
        }
        if (!active) {
            out.push_back("ERR NO_INIT");
            continue;
        }
        dispatch(mission, journal, cmd, out);
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}
