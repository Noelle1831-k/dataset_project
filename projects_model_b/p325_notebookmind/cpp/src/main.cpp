#include "common.hpp"
using namespace std;
using namespace engine;

struct DispatchResult {
    vector<string> lines;
    bool stop = false;
};

static string trim_line(const string& text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) {
        first += 1;
    }
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) {
        last -= 1;
    }
    return text.substr(first, last - first);
}

static DispatchResult dispatch(OperationEngine& engine, const string& verb,
                               const vector<Field>& fields) {
    DispatchResult result;
    if (verb == "EXIT" || verb == "QUIT") {
        if (!fields.empty()) {
            result.lines.push_back(err_line("ARG"));
        }
        result.stop = true;
        return result;
    }
    if (verb == "FIND") {
        result.lines = run_find(engine.registry, fields);
        return result;
    }
    if (verb == "BOARD") {
        result.lines = run_board(engine.registry, fields);
        return result;
    }
    result.lines = engine.handle(verb, fields);
    return result;
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        const string text = trim_line(raw);
        if (text.empty()) {
            continue;
        }
        Line token = lex_line(text);
        if (token.verb.empty() || token.syntactic) {
            cout << err_line("SYNTAX") << '\n';
            continue;
        }
        DispatchResult result;
        try {
            result = dispatch(engine, token.verb, token.fields);
        } catch (...) {
            cout << err_line("SYNTAX") << '\n';
            continue;
        }
        for (const string& line : result.lines) {
            cout << line << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
