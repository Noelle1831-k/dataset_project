#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {
static string report(OperationEngine &engine, const Tokens &tokens) {
    const Game &game = engine.game();
    if (tokens.size() == 1) return renderSummary(game);
    string mode = tokens[1];
    transform(mode.begin(), mode.end(), mode.begin(), ::toupper);
    if (mode == "TOP") {
        Pairs pairs = lex::parsePairs(Tokens(tokens.begin() + 2, tokens.end()));
        lex::onlyKeys(pairs, {"n", "key"});
        string key = pairs.count("key") ? pairs["key"] : "";
        i64 limit = lex::bounded(pairs, "n", 1, 10);
        return renderTop(game.menu, key, limit);
    }
    if (mode == "FILTER") {
        Pairs pairs = lex::parsePairs(Tokens(tokens.begin() + 2, tokens.end()));
        lex::onlyKeys(pairs, {"kind", "min", "max"});
        string kind = pairs.count("kind") ? pairs["kind"] : "";
        i64 low;
        i64 high;
        if (kind == "menu") {
            low = lex::bounded(pairs, "min", 0, 1000);
            high = lex::bounded(pairs, "max", 0, 1000);
        } else if (kind == "staff") {
            low = lex::bounded(pairs, "min", 0, 100);
            high = lex::bounded(pairs, "max", 0, 100);
        } else throw Error("BAD_ARG");
        return renderFilter(game, kind, low, high);
    }
    throw Error("BAD_ARG");
}
} // namespace engine

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        try {
            Tokens tokens = lex::tokenize(line);
            if (tokens.empty()) continue;
            string command = tokens[0];
            transform(command.begin(), command.end(), command.begin(), ::toupper);
            if (command == "EXIT" || command == "QUIT") return 0;
            string output = command == "REPORT" ? report(engine, tokens) : engine.handle(tokens, journal);
            if (!output.empty()) cout << output << '\n';
        } catch (const Error &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
