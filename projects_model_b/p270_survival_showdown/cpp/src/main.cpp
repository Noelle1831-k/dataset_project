#include "common.hpp"

using namespace std;
using namespace engine;

static string goodbye(const Engine &engine) {
    ostringstream out;
    if (!engine.initialized) {
        return "BYE score=0 kills=0 wave=0 tick=0";
    }
    out << "BYE score=" << engine.score << " kills=" << engine.kills
        << " wave=" << dom_current_wave(engine.player, engine.kills)
        << " tick=" << engine.tick;
    return out.str();
}

int main(void) {
    Engine engine;
    vector<string> lines;
    string raw;
    while (getline(cin, raw)) {
        Lexed parsed = lex_tokenize(raw);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.error.empty()) {
            lines.push_back("ERR " + parsed.error);
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.tokens.empty()) {
                lines.push_back("ERR BAD_ARG");
                continue;
            }
            lines.push_back(goodbye(engine));
            break;
        }
        engine.handle(parsed.command, parsed.tokens, lines);
    }
    for (const string &line : lines) {
        cout << line << "\n";
    }
    return 0;
}
