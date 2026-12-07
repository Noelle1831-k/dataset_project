#include "common.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

namespace {

struct CommandResult {
    string text;
    bool stop = false;
};

CommandResult dispatch(Registry& registry, OperationEngine& engine,
                       MetricsCalculator& metrics, const string& line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) return {"", false};
    string command = upperText(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) return {"ERR SYNTAX", false};
        return {"", true};
    }
    if (command == "NEW") return {engine.create(tokens), false};
    if (command == "EDIT") return {engine.edit(tokens), false};
    if (command == "REMOVE") return {engine.remove(tokens), false};
    if (command == "UNDO") return {engine.undo(tokens), false};
    if (command == "INSPECT") {
        if (tokens.size() != 2) return {"ERR SYNTAX", false};
        if (upperText(tokens[1]) == "STATS") return {metrics.stats(), false};
        if (!validId(tokens[1])) return {"ERR ID", false};
        const Image* image = registry.get(tokens[1]);
        if (image == nullptr) return {"ERR NOT_FOUND", false};
        return {metrics.inspect(*image), false};
    }
    if (command == "FIND") {
        vector<string> args(tokens.begin() + 1, tokens.end());
        return {findImages(registry, args), false};
    }
    if (command == "RANK") {
        vector<string> args(tokens.begin() + 1, tokens.end());
        return {rankImages(registry, args), false};
    }
    return {"ERR SYNTAX", false};
}

int run() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    MetricsCalculator metrics(registry);
    string line;
    while (getline(cin, line)) {
        CommandResult result = dispatch(registry, engine, metrics, line);
        if (!result.text.empty()) {
            cout << result.text << '\n';
        }
        if (result.stop) break;
    }
    return 0;
}

}  // namespace

int main() {
    return run();
}
