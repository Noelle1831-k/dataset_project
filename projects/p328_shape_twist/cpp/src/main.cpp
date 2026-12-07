#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace app {

static bool handleInit(const vector<string> &tokens, Engine &engine) {
    if (tokens.size() != 4) {
        cout << "ERR ARGS\n";
        return false;
    }
    int width = 0;
    int height = 0;
    if (!parseBounded(tokens[1], 1, 40, &width) ||
        !parseBounded(tokens[2], 1, 40, &height)) {
        cout << "ERR INT\n";
        return false;
    }
    string mask = "";
    if (!parseMask(tokens[3], &mask)) {
        cout << "ERR MASK\n";
        return false;
    }
    engine = createEngine(width, height, mask);
    cout << "OK INIT " << width << " " << height << " "
         << targetCount(engine) << "\n";
    return true;
}

static void handlePiece(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR ARGS\n";
        return;
    }
    if (!validId(tokens[1])) {
        cout << "ERR ID\n";
        return;
    }
    string kind = "";
    int rot = 0;
    int flip = 0;
    bool kindOk = parseKind(tokens[2], &kind);
    bool rotOk = parseBounded(tokens[3], 0, 3, &rot);
    bool flipOk = parseBounded(tokens[4], 0, 1, &flip);
    if (!kindOk || !rotOk || !flipOk) {
        cout << "ERR PIECE\n";
        return;
    }
    string error = registerPiece(engine, tokens[1], kind, rot, flip);
    if (!error.empty()) {
        cout << "ERR " << error << "\n";
        return;
    }
    Piece *piece = findPiece(engine, tokens[1]);
    cout << "OK PIECE " << tokens[1] << " " << piece->cells.size() << "\n";
}

static void handlePlace(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        cout << "ERR ARGS\n";
        return;
    }
    if (!validId(tokens[1])) {
        cout << "ERR ID\n";
        return;
    }
    int anchorX = 0;
    int anchorY = 0;
    if (!parseBounded(tokens[2], -1000000, 1000000, &anchorX) ||
        !parseBounded(tokens[3], -1000000, 1000000, &anchorY)) {
        cout << "ERR INT\n";
        return;
    }
    string error = "";
    if (!placePiece(engine, tokens[1], anchorX, anchorY, error)) {
        cout << "ERR " << error << "\n";
        return;
    }
    cout << "OK PLACE " << tokens[1] << " " << anchorX << " " << anchorY
         << " " << coveredCount(engine) << " " << targetCount(engine) << "\n";
}

static void handleUndo(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() > 3) {
        cout << "ERR ARGS\n";
        return;
    }
    int steps = 1;
    if (tokens.size() == 3) {
        long long parsed = 0;
        if (!parseIntStrict(tokens[2], &parsed)) {
            cout << "ERR ARGS\n";
            return;
        }
        steps = static_cast<int>(parsed);
    }
    int left = 0;
    if (!undoSteps(engine, steps, &left)) {
        cout << "ERR UNDO\n";
        return;
    }
    cout << "OK UNDO " << steps << " " << left << "\n";
}

static void handleQuery(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR ARGS\n";
        return;
    }
    int box[4] = {0, 0, 0, 0};
    if (!parseRect(tokens, 1, engine.w, engine.h, box)) {
        cout << "ERR RECT\n";
        return;
    }
    RectStats stats = scanRect(engine, box[0], box[1], box[2], box[3]);
    cout << "QUERY " << stats.targets << " " << stats.covered << " "
         << stats.gaps << " " << stats.free << " " << stats.covBp << "\n";
}

static void handleRank(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        cout << "ERR ARGS\n";
        return;
    }
    int limit = 0;
    if (!parseBounded(tokens[1], 1, 1000, &limit)) {
        cout << "ERR RANGE\n";
        return;
    }
    RankResult result = rankCandidates(engine, limit);
    cout << "RANK " << result.rows.size() << " " << result.candidates << "\n";
    for (size_t index = 0; index < result.rows.size(); index += 1) {
        const RankRow &row = result.rows[index];
        cout << "P " << row.id << " " << row.kind << " " << row.fits << " "
             << row.bestX << " " << row.bestY << "\n";
    }
}

static void handleStats(Engine &engine, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR ARGS\n";
        return;
    }
    cout << formatStats(computeStats(engine)) << "\n";
}

static int run() {
    Engine engine;
    bool hasState = false;
    string line = "";
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        string command = toUpper(tokens[0]);
        if (command == "QUIT") {
            break;
        }
        if (command == "INIT") {
            hasState = handleInit(tokens, engine);
            continue;
        }
        if (!hasState) {
            cout << "ERR STATE\n";
            continue;
        }
        if (command == "PIECE") {
            handlePiece(engine, tokens);
        } else if (command == "PLACE") {
            handlePlace(engine, tokens);
        } else if (command == "UNDO") {
            handleUndo(engine, tokens);
        } else if (command == "QUERY") {
            handleQuery(engine, tokens);
        } else if (command == "RANK") {
            handleRank(engine, tokens);
        } else if (command == "STATS") {
            handleStats(engine, tokens);
        } else {
            cout << "ERR CMD\n";
        }
    }
    return 0;
}

}  // namespace app

int main() {
    return app::run();
}
