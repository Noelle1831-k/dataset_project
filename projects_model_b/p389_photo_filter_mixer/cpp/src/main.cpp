#include "common.hpp"

namespace engine {

using namespace std;

vector<string> dispatch(OperationEngine &engine, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "DEFINE") {
        return engine.define(tokens);
    }
    if (command == "LOAD") {
        return engine.load(tokens);
    }
    if (command == "APPLY") {
        return engine.apply(tokens);
    }
    if (command == "ADJUST") {
        return engine.adjust(tokens);
    }
    if (command == "INSPECT") {
        return engine.inspect(tokens);
    }
    if (command == "SEARCH") {
        return engine.search(tokens);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(tokens);
    }
    return {"ERR CMD"};
}

}  // namespace engine

int main() {
    using namespace std;
    using namespace engine;
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        optional<string> text = clean_line(raw);
        if (!text.has_value()) {
            continue;
        }
        vector<string> tokens = tokenize(text.value());
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(engine, tokens);
        for (const string &line : lines) {
            cout << line << '\n';
        }
    }
    return 0;
}
