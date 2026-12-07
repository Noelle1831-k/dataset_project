#include "app.hpp"

using namespace std;

static vector<string> dispatch(const vector<string> &toks, Board &board,
                               History &hist, Stats &stats) {
    vector<string> out;
    const string &cmd = toks[0];
    if (cmd == "INIT") {
        vector<string> args(toks.begin() + 1, toks.end());
        int rows = 0;
        int cols = 0;
        if (!parseDims(args, rows, cols)) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(doInit(board, hist, stats, rows, cols));
        return out;
    }
    if (cmd == "SET") {
        if (toks.size() != 4) {
            out.push_back("ERR ARG");
            return out;
        }
        vector<string> args(toks.begin() + 1, toks.begin() + 3);
        int r = 0;
        int c = 0;
        int value = 0;
        if (!parseCell(args, r, c) || !parseValue(toks, 3, value)) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(doSet(board, hist, stats, r, c, value));
        return out;
    }
    if (cmd == "CLICK") {
        if (toks.size() != 3) {
            out.push_back("ERR ARG");
            return out;
        }
        vector<string> args(toks.begin() + 1, toks.end());
        int r = 0;
        int c = 0;
        if (!parseCell(args, r, c)) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(doClick(board, hist, stats, r, c));
        return out;
    }
    bool noArgs = cmd == "UNDO" || cmd == "SOLVE" || cmd == "STATE" ||
                  cmd == "COUNT" || cmd == "EVAL" || cmd == "STATS";
    if (noArgs && toks.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!board.active) {
        out.push_back("ERR STATE");
        return out;
    }
    if (cmd == "UNDO") {
        out.push_back(doUndo(board, hist, stats));
    } else if (cmd == "SOLVE") {
        stats.solves += 1;
        out = solveReport(board);
    } else if (cmd == "STATE") {
        out = renderState(board);
    } else if (cmd == "COUNT") {
        out.push_back(countReport(board));
    } else if (cmd == "EVAL") {
        out.push_back(evalReport(board));
    } else if (cmd == "STATS") {
        out.push_back(statsReport(board, hist, stats));
    } else {
        out.push_back("ERR CMD");
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Board board;
    History hist;
    Stats stats;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            if (toks.size() != 1) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        vector<string> out = dispatch(toks, board, hist, stats);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
