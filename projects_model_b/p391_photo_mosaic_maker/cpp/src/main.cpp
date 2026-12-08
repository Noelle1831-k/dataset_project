#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> filterCommand(const vector<string>& tokens,
                             const Registry& registry) {
    if (tokens.size() != 7 && tokens.size() != 8) {
        return {"ERR SYNTAX"};
    }
    const vector<string> args(tokens.begin() + 1, tokens.end());
    const WindowSpec window = decodeWindow(args);
    if (!window.ok) {
        return {"ERR " + window.error};
    }
    const vector<Hit> hits = filterTiles(registry, window.bounds, window.top);
    return formatFilter(hits, registry.totalTiles());
}

vector<string> reportCommand(const vector<string>& tokens,
                             const Registry& registry) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    if (!isIdent(tokens[1])) {
        return {"ERR ARG"};
    }
    const Mosaic* mosaic = registry.mosaic(tokens[1]);
    if (mosaic == nullptr) {
        return {"ERR NO_MOSAIC"};
    }
    return {formatReport(computeReport(registry, *mosaic))};
}

int runCli() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        const string& command = tokens[0];
        vector<string> lines;
        bool stop = false;
        if (command == "TILE") {
            lines = engine.registerTile(tokens);
        } else if (command == "MOSAIC") {
            lines = engine.createMosaic(tokens);
        } else if (command == "PLACE") {
            lines = engine.placeTile(tokens);
        } else if (command == "CLEAR") {
            lines = engine.clearCell(tokens);
        } else if (command == "FILTER") {
            lines = filterCommand(tokens, registry);
        } else if (command == "REPORT") {
            lines = reportCommand(tokens, registry);
        } else if (command == "ROLLBACK") {
            lines = engine.rollback(tokens);
        } else if (command == "EXIT" || command == "QUIT") {
            stop = true;
        } else {
            lines = {"ERR SYNTAX"};
        }
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::runCli();
}
