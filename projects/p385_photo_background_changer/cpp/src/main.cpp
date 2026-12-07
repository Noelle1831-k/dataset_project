#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static vector<string> handleNew(State &state, const vector<string> &args) {
    vector<string> out;
    Canvas header;
    string err = parseCanvasHeader(args, header);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    if (canvasCount(state) >= MAX_CANVASES) {
        out.push_back("ERR LIMIT");
        return out;
    }
    if (findCanvas(state, header.id) != nullptr) {
        out.push_back("ERR EXISTS");
        return out;
    }
    recordHistory(state, header.id);
    addCanvas(state, header.id, header.w, header.h, header.bg);
    out.push_back("OK " + header.id);
    return out;
}

static vector<string> handleSubject(State &state, const vector<string> &args) {
    vector<string> out;
    string cid;
    int x = 0;
    int y = 0;
    int rw = 0;
    int rh = 0;
    string err = parseRect(args, cid, x, y, rw, rh);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    err = cmdSubject(state, cid, x, y, rw, rh);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    const Canvas *canvas = findCanvasConst(state, cid);
    out.push_back("OK " + to_string(canvas->subject));
    return out;
}

static vector<string> handleRefine(State &state, const vector<string> &args) {
    vector<string> out;
    string cid;
    string mode;
    int steps = 0;
    string err = parseRefine(args, cid, mode, steps);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    err = cmdRefine(state, cid, mode, steps);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    const Canvas *canvas = findCanvasConst(state, cid);
    out.push_back("OK " + to_string(canvas->subject));
    return out;
}

static vector<string> handleApply(State &state, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARGS");
        return out;
    }
    string cid;
    string color;
    if (!parseIdToken(args[0], cid) || !parseColorToken(args[1], color)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    string err = cmdApply(state, cid, color);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK " + cid + " " + color);
    return out;
}

static vector<string> handleShow(State &state, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    string cid;
    if (!parseIdToken(args[0], cid)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    return cmdShow(state, cid);
}

static vector<string> handleRank(State &state, const vector<string> &args) {
    vector<string> out;
    int limit = 0;
    int floor = 0;
    string err = parseRank(args, limit, floor);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    return rankLines(state, limit, floor);
}

static vector<string> handleDrop(State &state, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    string cid;
    if (!parseIdToken(args[0], cid)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    string err = cmdDrop(state, cid);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK " + cid);
    return out;
}

static vector<string> handleUndo(State &state, const vector<string> &args) {
    vector<string> out;
    if (!args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }
    string cid;
    string err = undoHistory(state, cid);
    if (!err.empty()) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK " + cid);
    return out;
}

vector<string> dispatch(State &state, const string &line) {
    vector<string> tokens;
    splitLine(line, tokens);
    if (tokens.empty()) {
        return vector<string>();
    }
    string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = static_cast<char>(cmd[i] - 'a' + 'A');
        }
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "QUIT") {
        return vector<string>(1, "__QUIT__");
    }
    if (cmd == "NEW") {
        return handleNew(state, args);
    }
    if (cmd == "SUBJECT") {
        return handleSubject(state, args);
    }
    if (cmd == "REFINE") {
        return handleRefine(state, args);
    }
    if (cmd == "APPLY") {
        return handleApply(state, args);
    }
    if (cmd == "SHOW") {
        return handleShow(state, args);
    }
    if (cmd == "RANK") {
        return handleRank(state, args);
    }
    if (cmd == "DROP") {
        return handleDrop(state, args);
    }
    if (cmd == "UNDO") {
        return handleUndo(state, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return vector<string>(1, "ERR ARGS");
        }
        return vector<string>(1, statsLine(state));
    }
    return vector<string>(1, "ERR SYNTAX");
}

int main() {
    State state = newStore();
    string line;
    while (getline(cin, line)) {
        vector<string> out = dispatch(state, line);
        if (out.size() == 1 && out[0] == "__QUIT__") {
            break;
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
