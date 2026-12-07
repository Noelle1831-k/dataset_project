#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> single(const string &line) {
    vector<string> lines;
    lines.push_back(line);
    return lines;
}

vector<string> dispatchCommand(Canvas &canvas, vector<Frame> &stack, const string &cmd,
                               const vector<string> &args) {
    if (cmd == "CANVAS") {
        return single(cmdCanvas(canvas, args));
    }
    if (cmd == "ADD") {
        return single(cmdAdd(canvas, args));
    }
    if (cmd == "MOVE") {
        return single(cmdMove(canvas, args));
    }
    if (cmd == "STYLE") {
        return single(cmdStyle(canvas, args));
    }
    if (cmd == "LINK") {
        return single(cmdLink(canvas, args));
    }
    if (cmd == "DEL") {
        return single(cmdDel(canvas, args));
    }
    if (cmd == "UNDO") {
        return single(cmdUndo(canvas, args, stack));
    }
    if (cmd == "QUERY") {
        return queryDispatch(canvas, args);
    }
    if (cmd == "RANK") {
        return cmdRank(canvas, args);
    }
    if (cmd == "STATS") {
        if (args.size() != 0) {
            return single("ERR BAD_ARG");
        }
        if (!canvasReady(canvas)) {
            return single("ERR NO_CANVAS");
        }
        return statsLines(canvas);
    }
    if (cmd == "EXPORT") {
        if (args.size() != 0) {
            return single("ERR BAD_ARG");
        }
        return exportLines(canvas);
    }
    return single("ERR BAD_CMD");
}

int main(void) {
    Canvas canvas;
    canvasInit(canvas);
    vector<Frame> stack;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.size() == 0) {
            continue;
        }
        string cmd = tokens[0];
        for (size_t i = 0; i < cmd.size(); i++) {
            if (cmd[i] >= 'a' && cmd[i] <= 'z') {
                cmd[i] = static_cast<char>(cmd[i] - 'a' + 'A');
            }
        }
        if (cmd == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> out;
        if (shouldRecord(cmd)) {
            Frame frame = snapshot(canvas, cmd);
            out = dispatchCommand(canvas, stack, cmd, args);
            if (out.size() > 0 && out[0].compare(0, 2, "OK") == 0) {
                pushFrame(stack, frame);
            }
        } else {
            out = dispatchCommand(canvas, stack, cmd, args);
        }
        for (size_t i = 0; i < out.size(); i++) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
