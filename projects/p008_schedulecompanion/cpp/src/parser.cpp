#include "app.hpp"

using namespace std;

vector<string> splitWs(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInt(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token.size() == 1) {
            return false;
        }
        start = 1;
    }
    for (size_t i = start; i < token.size(); i++) {
        if (!isdigit((unsigned char)token[i])) {
            return false;
        }
    }
    int parsed = 0;
    for (size_t i = start; i < token.size(); i++) {
        parsed = parsed * 10 + (token[i] - '0');
    }
    value = token[0] == '-' ? -parsed : parsed;
    return true;
}

bool inRange(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool isStatusName(const string &name) {
    return name == "plan" || name == "active" || name == "progressing" || name == "done";
}

bool isFieldName(const string &name) {
    return name == "title" || name == "priority" || name == "duration" ||
           name == "slot" || name == "progress";
}
