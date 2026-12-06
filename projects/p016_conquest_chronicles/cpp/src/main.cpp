#include "app.hpp"

using namespace std;

static void uppercase(string &text) {
    for (size_t index = 0; index < text.size(); index += 1) {
        text[index] = static_cast<char>(toupper(static_cast<unsigned char>(text[index])));
    }
}

int main() {
    Store empire;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::split(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        uppercase(command);
        if (command == "INIT") {
            if (tokens.size() != 3) {
                parser::error("SYNTAX");
                continue;
            }
            int gold = 0;
            int food = 0;
            if (!parser::parse_nonneg(tokens[1], &gold) || gold > 1000000000) {
                parser::error("ARG");
                continue;
            }
            if (!parser::parse_nonneg(tokens[2], &food) || food > 1000000000) {
                parser::error("ARG");
                continue;
            }
            empire = Store(gold, food);
            cout << "OK INIT " << gold << " " << food << " 0\n";
        } else if (command == "ADD") {
            mutations::add(empire, tokens);
        } else if (command == "TRAIN") {
            mutations::train(empire, tokens);
        } else if (command == "ATTACK") {
            mutations::attack(empire, tokens);
        } else if (command == "RAZE") {
            mutations::raze(empire, tokens);
        } else if (command == "UNDO") {
            if (tokens.size() != 2) {
                parser::error("SYNTAX");
                continue;
            }
            int steps = 0;
            if (!parser::parse_int(tokens[1], &steps) || steps < 1 || steps > 1000000) {
                parser::error("ARG");
                continue;
            }
            int actual = history::undo(empire, steps);
            if (actual == 0) {
                parser::error("HISTORY");
            } else {
                cout << "OK UNDO " << actual << " " << history::size(empire) << "\n";
            }
        } else if (command == "QUERY") {
            query::run(empire, tokens);
        } else if (command == "RANK") {
            ranking::run(empire, tokens);
        } else if (command == "STATS") {
            analytics::run(empire, tokens);
        } else if (command == "QUIT") {
            if (tokens.size() != 1) {
                parser::error("SYNTAX");
                continue;
            }
            break;
        } else {
            parser::error("COMMAND");
        }
    }
    return 0;
}
