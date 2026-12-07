#include "app.hpp"

using namespace std;

static const size_t MAX_DEPTH = 64;

bool shouldRecord(const string &cmd) {
    return cmd == "CANVAS" || cmd == "ADD" || cmd == "MOVE" ||
           cmd == "STYLE" || cmd == "LINK" || cmd == "DEL";
}

Frame snapshot(const Canvas &canvas, const string &cmd) {
    Frame frame;
    frame.cmd = cmd;
    frame.width = canvas.width;
    frame.height = canvas.height;
    frame.nextLayer = canvas.nextLayer;
    frame.linkCount = canvas.linkCount;
    frame.elements = canvas.elements;
    frame.links = canvas.links;
    frame.order = canvas.order;
    return frame;
}

void pushFrame(vector<Frame> &stack, const Frame &frame) {
    stack.push_back(frame);
    while (stack.size() > MAX_DEPTH) {
        stack.erase(stack.begin());
    }
}

string replay(Canvas &canvas, const Frame &frame) {
    canvas.width = frame.width;
    canvas.height = frame.height;
    canvas.nextLayer = frame.nextLayer;
    canvas.elements = frame.elements;
    canvas.links = frame.links;
    canvas.linkCount = countLinks(canvas.links);
    canvas.order = frame.order;
    return frame.cmd;
}

string cmdUndo(Canvas &canvas, const vector<string> &args, vector<Frame> &stack) {
    if (args.size() != 0) {
        return "ERR BAD_ARG";
    }
    if (stack.size() == 0) {
        return "ERR EMPTY_HISTORY";
    }
    Frame frame = stack.back();
    stack.pop_back();
    string name = replay(canvas, frame);
    return "OK UNDO " + name;
}

size_t historyDepth(const vector<Frame> &stack) {
    return stack.size();
}
