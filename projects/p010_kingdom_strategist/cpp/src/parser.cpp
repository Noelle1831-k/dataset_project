#include "app.hpp"

#include <cctype>

using namespace std;

static const char *UNIT_NAMES[4] = {"infantry", "archer", "cavalry", "siege"};
static const char *BUILD_NAMES[5] = {"farm", "barracks", "market", "quarry", "wall"};

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long total = 0;
    while (index < text.size()) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        total = total * 10 + (text[index] - '0');
        if (total > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    value = static_cast<int>(sign * total);
    return true;
}

int unit_index(const string &name) {
    for (int index = 0; index < 4; index += 1) {
        if (name == UNIT_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

int building_index(const string &name) {
    for (int index = 0; index < 5; index += 1) {
        if (name == BUILD_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

bool is_quit(const vector<string> &tokens) {
    return tokens.size() == 1 && tokens[0] == "QUIT";
}
