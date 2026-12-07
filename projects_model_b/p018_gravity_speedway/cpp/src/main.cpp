#include "common.hpp"
using namespace std;
using namespace engine;

using Handler = vector<string> (Engine::*)(const map<string, string> &);

int main() {
    Engine engine;
    const map<string, Handler> handlers = {
        {"REGISTER", &Engine::register_racer},
        {"RUN", &Engine::run},
        {"TUNE", &Engine::tune},
        {"ROLLBACK", &Engine::rollback},
        {"FILTER", &Engine::filter},
        {"LEADERBOARD", &Engine::leaderboard},
    };
    string raw_line;
    while (getline(cin, raw_line)) {
        string line = trim_copy(raw_line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        vector<string> tokens = tokenize_line(line);
        string command = tokens[0];
        for (char &ch : command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            break;
        }
        vector<string> field_tokens(tokens.begin() + 1, tokens.end());
        LexResult decoded = decode_fields(field_tokens);
        if (!decoded.ok) {
            cout << decoded.error << '\n';
            continue;
        }
        auto found = handlers.find(command);
        if (found == handlers.end()) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        Handler handler = found->second;
        for (const string &output : (engine.*handler)(decoded.fields)) {
            cout << output << '\n';
        }
    }
    return 0;
}
