#include "app.hpp"

namespace tg {

static std::string upperCase(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

std::string doUndo(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return err("BADARGS");
    }
    long long count = 0;
    if (!parseUint(args[0], count) || count < 1 || count > 100) {
        return err("RANGE");
    }
    if (!history.canUndo(static_cast<int>(count))) {
        return err("STACK");
    }
    int done = history.undo(store, static_cast<int>(count));
    std::vector<std::string> parts;
    parts.push_back(std::to_string(done));
    parts.push_back(std::to_string(history.depth()));
    return okLine("UNDO", parts);
}

std::string dispatch(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::string name = upperCase(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (name == "LAYER") {
        return doLayer(store, history, args);
    }
    if (name == "SET") {
        return doSet(store, history, args);
    }
    if (name == "FILL") {
        return doFill(store, history, args);
    }
    if (name == "NOISE") {
        return doNoise(store, history, args);
    }
    if (name == "BLEND") {
        return doBlend(store, history, args);
    }
    if (name == "TILE") {
        return doTile(store, history, args);
    }
    if (name == "UNDO") {
        return doUndo(store, history, args);
    }
    if (name == "STATS") {
        if (args.empty()) {
            return globalLine(store);
        }
        if (args.size() != 1) {
            return err("BADARGS");
        }
        Layer *layer = store.get(args[0]);
        return layer == NULL ? err("NOENT") : statsLine(*layer);
    }
    if (name == "HIST") {
        if (args.size() != 1) {
            return err("BADARGS");
        }
        Layer *layer = store.get(args[0]);
        return layer == NULL ? err("NOENT") : histLine(*layer);
    }
    if (name == "RANK") {
        if (args.size() != 1) {
            return err("BADARGS");
        }
        long long limit = 0;
        if (!parseUint(args[0], limit) || limit < 1 || limit > 1000) {
            return err("RANGE");
        }
        return rankLine(store, static_cast<int>(limit));
    }
    return err("SYNTAX");
}

int run() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperCase(tokens[0]) == "QUIT") {
            break;
        }
        std::cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}

}

int main() {
    return tg::run();
}
