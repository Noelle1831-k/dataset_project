#include "app.hpp"

#include <cctype>
#include <iostream>

using namespace std;

static string trim(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace((unsigned char)text[begin])) {
        begin += 1;
    }
    while (end > begin && isspace((unsigned char)text[end - 1])) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

static string upperCopy(const string &text) {
    string copy = text;
    for (char &ch : copy) {
        ch = static_cast<char>(toupper((unsigned char)ch));
    }
    return copy;
}

vector<string> dispatch(Store &store, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    string command = upperCopy(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "TEMPO") {
        return setTempo(store, args);
    } else if (command == "ADD") {
        return addStep(store, args);
    } else if (command == "SET") {
        return setStep(store, args);
    } else if (command == "DEL") {
        return deleteStep(store, args);
    } else if (command == "MOVE") {
        return moveStep(store, args);
    } else if (command == "TRANSPOSE") {
        return transpose(store, args);
    } else if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR ARGS"};
        }
        return undo(store);
    } else if (command == "LIST") {
        return listRange(store, args);
    } else if (command == "RANK") {
        return rankSteps(store, args);
    } else if (command == "STATS") {
        return stats(store, args);
    }
    return {"ERR SYNTAX"};
}

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        string text = trim(line);
        if (text.empty()) {
            continue;
        }
        if (upperCopy(text) == "QUIT") {
            break;
        }
        for (const string &out : dispatch(store, text)) {
            cout << out << "\n";
        }
    }
    return 0;
}
