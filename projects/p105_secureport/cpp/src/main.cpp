#include "app.hpp"

namespace app {

string upperCopy(const string &text) {
    string result = text;
    for (size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

vector<string> dispatch(Registry &reg, Journal &journal, const vector<string> &tokens) {
    const string command = upperCopy(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    for (size_t index = 0; index < args.size(); index += 1) {
        if (args[index].empty()) {
            return {"ERR SYNTAX"};
        }
    }
    if (command == "ADD") {
        return mutations::addPort(reg, journal, args);
    }
    if (command == "UPD") {
        return mutations::updatePort(reg, journal, args);
    }
    if (command == "DEL") {
        return mutations::deletePort(reg, journal, args);
    }
    if (command == "CONN") {
        return mutations::connect(reg, journal, args);
    }
    if (command == "LIST") {
        return query::listPorts(reg, args);
    }
    if (command == "SCAN") {
        return query::rangeScan(reg, args);
    }
    if (command == "TOP") {
        return ranking::topPorts(reg, args);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return {"ERR ARG"};
        }
        return analytics::stats(reg);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR ARG"};
        }
        return history::undo(reg, journal);
    }
    return {"ERR SYNTAX"};
}

int run() {
    Registry reg = store::newRegistry();
    Journal journal = history::newJournal();
    string line;
    while (std::getline(std::cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperCopy(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> output = dispatch(reg, journal, tokens);
        for (size_t index = 0; index < output.size(); index += 1) {
            std::cout << output[index] << "\n";
        }
    }
    return 0;
}

}  // namespace app

int main(void) {
    return app::run();
}
