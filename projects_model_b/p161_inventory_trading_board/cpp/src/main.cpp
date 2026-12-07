#include "common.hpp"

namespace engine {
using namespace std;
using namespace engine;

namespace {

vector<string> route(Engine &eng, const vector<string> &tokens, bool &stop) {
    // Uppercase verbs only; identifiers keep their exact spelling.
    const string cmd = lex_upper(tokens[0]);
    if (cmd == "REGISTER") {
        return ops_register(eng, tokens);
    }
    if (cmd == "POST") {
        return ops_post(eng, tokens);
    }
    if (cmd == "BUY") {
        return ops_buy(eng, tokens);
    }
    if (cmd == "REMOVE") {
        return ops_remove(eng, tokens);
    }
    if (cmd == "FILTER") {
        return ops_filter(eng, tokens);
    }
    if (cmd == "RATE") {
        return ops_rate(eng, tokens);
    }
    if (cmd == "ROLLBACK") {
        return ops_rollback(eng, tokens);
    }
    if (cmd == "EXIT" || cmd == "QUIT") {
        stop = true;
        return vector<string>();
    }
    return vector<string>{"ERR UNKNOWN_CMD " + cmd};
}

}  // namespace

}  // namespace engine

int main() {
    using namespace std;
    using namespace engine;
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> lines;
        try {
            lines = route(engine, tokens, stop);
        } catch (const std::exception &) {
            lines = vector<string>{"ERR BAD_ARG internal"};
        }
        for (const string &out : lines) {
            cout << out << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
