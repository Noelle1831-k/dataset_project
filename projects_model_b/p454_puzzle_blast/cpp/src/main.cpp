#include "common.hpp"
using namespace std;
using namespace engine;

struct InitArgs {
    int width;
    int height;
    int colors;
    i64 seed;
};

InitArgs decodeInit(const vector<string> &tokens) {
    if (tokens.size() != 5) throw ProtocolError("ERR ARGS");
    InitArgs args;
    args.width = static_cast<int>(requireRange(decodeInt(tokens[1]), 4, 10));
    args.height = static_cast<int>(requireRange(decodeInt(tokens[2]), 4, 10));
    args.colors = static_cast<int>(requireRange(decodeInt(tokens[3]), 3, 5));
    args.seed = requireRange(decodeInt(tokens[4]), 0, 2147483647LL);
    return args;
}

void emit(const vector<string> &lines) {
    for (const auto &line : lines) cout << line << '\n';
}

CommandResult process(const vector<string> &tokens, GameState &state,
                      bool &initialized, JournalLog &journal) {
    CommandResult result;
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        result.stop = true;
        return result;
    }
    if (command == "INIT") {
        try {
            InitArgs args = decodeInit(tokens);
            state = initialState(args.width, args.height, args.colors, args.seed);
            journal.clear();
            initialized = true;
            result.lines.push_back("OK INIT w=" + to_string(args.width) +
                " h=" + to_string(args.height) + " colors=" + to_string(args.colors) +
                " seed=" + to_string(args.seed) + " score=0 level=1");
        } catch (const ProtocolError &error) {
            result.lines.push_back(error.code);
        }
        return result;
    }
    if (!initialized) {
        result.lines.push_back("ERR STATE");
        return result;
    }
    try {
        if (command == "SWAP") {
            auto coords = parseExact(tokens, 4, -2147483648LL, 2147483647LL);
            SwapOutcome outcome = attemptSwap(state, coords, journal);
            if (!outcome.ok) result.lines.push_back(outcome.code);
            else result.lines.push_back("OK SWAP cleared=" + to_string(outcome.cleared) +
                " cascades=" + to_string(outcome.cascades) +
                " gain=" + to_string(outcome.gain) +
                " score=" + to_string(state.score) +
                " level=" + to_string(levelFor(state.score)));
        } else if (command == "UNDO") {
            if (tokens.size() != 1) throw ProtocolError("ERR ARGS");
            GameState restored;
            if (!undo(state, journal, restored)) throw ProtocolError("ERR NO_HISTORY");
            result.lines.push_back("OK UNDO score=" + to_string(state.score) +
                " moves=" + to_string(state.moves) +
                " level=" + to_string(levelFor(state.score)));
        } else if (command == "STATE") {
            if (tokens.size() != 1) throw ProtocolError("ERR ARGS");
            result.lines.push_back("STATE score=" + to_string(state.score) +
                " moves=" + to_string(state.moves) +
                " level=" + to_string(levelFor(state.score)) +
                " cells=" + to_string(static_cast<i64>(state.width) * state.height) +
                " colors=" + to_string(state.colors) + " rng=" + to_string(state.rng));
            for (int y = 0; y < state.height; y += 1) {
                string row = "R" + to_string(y) + " ";
                for (int x = 0; x < state.width; x += 1) {
                    if (x > 0) row += ",";
                    row += to_string(state.board[y][x]);
                }
                result.lines.push_back(row);
            }
        } else if (command == "QUERY") {
            QueryArgs args = parseQueryArgs(tokens);
            if (args.mode == "FILTER") {
                result.lines.push_back(filterColor(state, static_cast<int>(args.first)));
            } else if (args.mode == "CELL") {
                result.lines.push_back(lookupCell(state, args.first, args.second));
            } else {
                result.lines = rankColors(state, static_cast<int>(args.first));
            }
        } else if (command == "REPORT") {
            if (tokens.size() != 1) throw ProtocolError("ERR ARGS");
            result.lines.push_back(buildReport(state));
        } else {
            result.lines.push_back("ERR CMD");
        }
    } catch (const ProtocolError &error) {
        result.lines.clear();
        result.lines.push_back(error.code);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    GameState state;
    bool initialized = false;
    JournalLog journal;
    string line;
    while (getline(cin, line)) {
        auto tokens = tokenize(line);
        if (tokens.empty()) continue;
        CommandResult result = process(tokens, state, initialized, journal);
        emit(result.lines);
        if (result.stop) break;
    }
    return 0;
}
