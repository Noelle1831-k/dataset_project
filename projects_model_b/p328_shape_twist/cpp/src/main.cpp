#include "common.hpp"
using namespace std;
using namespace engine;

struct LineResult {
    vector<string> lines;
    bool stop = false;
};

bool hasKey(const Pairs &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

bool guarded(const Pairs &pairs, bool decoded,
             initializer_list<string> allowed, initializer_list<string> required) {
    if (!decoded) {
        return false;
    }
    set<string> allow(allowed.begin(), allowed.end());
    for (const auto &entry : pairs) {
        if (allow.find(entry.first) == allow.end()) {
            return false;
        }
    }
    for (const string &key : required) {
        if (!hasKey(pairs, key)) {
            return false;
        }
    }
    return true;
}

vector<string> dispatchInit(Engine &engine, const Pairs &pairs, bool decoded) {
    if (!guarded(pairs, decoded, {"rows", "cols", "mask"}, {"rows", "cols", "mask"})) {
        return {"ERR ARG"};
    }
    int rows = 0;
    int cols = 0;
    if (parseInt(pairs.at("rows"), 1, 12, rows) != Status::Ok ||
        parseInt(pairs.at("cols"), 1, 12, cols) != Status::Ok) {
        return {"ERR ARG"};
    }
    vector<vector<int>> mask;
    if (parseMask(pairs.at("mask"), rows, cols, mask) != Status::Ok) {
        return {"ERR MASK"};
    }
    return {engine.initialize(rows, cols, mask)};
}

vector<string> dispatchPlace(Engine &engine, const Pairs &pairs, bool decoded) {
    if (!guarded(pairs, decoded, {"id", "kind", "rot", "flip", "x", "y"},
                 {"id", "kind", "x", "y"})) {
        return {"ERR ARG"};
    }
    string pieceId;
    if (parseId(pairs.at("id"), pieceId) != Status::Ok) {
        return {"ERR ID"};
    }
    int x = 0;
    int y = 0;
    int rot = 0;
    int flip = 0;
    string rotText = hasKey(pairs, "rot") ? pairs.at("rot") : "0";
    string flipText = hasKey(pairs, "flip") ? pairs.at("flip") : "0";
    if (parseInt(pairs.at("x"), 0, engine.cols - 1, x) != Status::Ok ||
        parseInt(pairs.at("y"), 0, engine.rows - 1, y) != Status::Ok ||
        parseInt(rotText, 0, 3, rot) != Status::Ok ||
        parseInt(flipText, 0, 1, flip) != Status::Ok) {
        return {"ERR ARG"};
    }
    string kind = pairs.at("kind");
    char glyph = kind.size() == 1 ? kind[0] : '\0';
    return {engine.place(pieceId, glyph, rot, flip, x, y)};
}

vector<string> dispatchTwist(Engine &engine, const Pairs &pairs, bool decoded) {
    if (!guarded(pairs, decoded, {"id", "rot", "flip"}, {"id"}) ||
        (!hasKey(pairs, "rot") && !hasKey(pairs, "flip"))) {
        return {"ERR ARG"};
    }
    string pieceId;
    if (parseId(pairs.at("id"), pieceId) != Status::Ok) {
        return {"ERR ID"};
    }
    bool hasRot = hasKey(pairs, "rot");
    bool hasFlip = hasKey(pairs, "flip");
    int rot = 0;
    int flip = 0;
    if (hasRot && parseInt(pairs.at("rot"), 0, 3, rot) != Status::Ok) {
        return {"ERR ARG"};
    }
    if (hasFlip && parseInt(pairs.at("flip"), 0, 1, flip) != Status::Ok) {
        return {"ERR ARG"};
    }
    return {engine.twist(pieceId, hasRot, rot, hasFlip, flip)};
}

vector<string> dispatchRemove(Engine &engine, const Pairs &pairs, bool decoded) {
    if (!guarded(pairs, decoded, {"id"}, {"id"})) {
        return {"ERR ARG"};
    }
    string pieceId;
    if (parseId(pairs.at("id"), pieceId) != Status::Ok) {
        return {"ERR ID"};
    }
    return {engine.remove(pieceId)};
}

vector<string> dispatchUndo(Engine &engine, const Pairs &pairs, bool decoded) {
    if (!guarded(pairs, decoded, {"steps"}, {})) {
        return {"ERR ARG"};
    }
    string stepsText = hasKey(pairs, "steps") ? pairs.at("steps") : "1";
    int steps = 0;
    if (parseInt(stepsText, 1, 1000, steps) != Status::Ok) {
        return {"ERR ARG"};
    }
    return {engine.undo(steps)};
}

LineResult handleLine(Engine &engine, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    string command = tokens[0];
    if (command.find('=') != string::npos) {
        return {{"ERR UNKNOWN_CMD"}, false};
    }
    if (command == "EXIT" || command == "QUIT") {
        return tokens.size() == 1 ? LineResult{{}, true} : LineResult{{"ERR ARG"}, false};
    }
    set<string> known = {"INIT", "PLACE", "TWIST", "REMOVE", "EVAL", "UNDO", "STATE"};
    if (known.find(command) == known.end()) {
        return {{"ERR UNKNOWN_CMD"}, false};
    }
    vector<string> arguments(tokens.begin() + 1, tokens.end());
    Pairs pairs;
    bool decoded = decodePairs(arguments, pairs);
    if (command == "INIT") {
        return {dispatchInit(engine, pairs, decoded), false};
    }
    if (!engine.initialized) {
        return {{"ERR NO_INIT"}, false};
    }
    if (command == "PLACE") {
        return {dispatchPlace(engine, pairs, decoded), false};
    }
    if (command == "TWIST") {
        return {dispatchTwist(engine, pairs, decoded), false};
    }
    if (command == "REMOVE") {
        return {dispatchRemove(engine, pairs, decoded), false};
    }
    if (command == "UNDO") {
        return {dispatchUndo(engine, pairs, decoded), false};
    }
    if (command == "EVAL") {
        return {(!decoded || !pairs.empty()) ? vector<string>{"ERR ARG"} :
            vector<string>{engine.evaluate()}, false};
    }
    return {(!decoded || !pairs.empty()) ? vector<string>{"ERR ARG"} :
        engine.stateLines(), false};
}

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        LineResult result = handleLine(engine, line);
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
