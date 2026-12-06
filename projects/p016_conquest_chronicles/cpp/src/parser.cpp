#include "app.hpp"

using namespace std;

namespace parser {

vector<string> split(const string &line) {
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

bool parse_int(const string &text, int *output) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483648LL) {
            return false;
        }
        pos += 1;
    }
    if (negative) {
        if (value > 2147483648LL) {
            return false;
        }
        *output = static_cast<int>(-value);
    } else {
        if (value > 2147483647LL) {
            return false;
        }
        *output = static_cast<int>(value);
    }
    return true;
}

bool parse_nonneg(const string &text, int *output) {
    int value = 0;
    if (!parse_int(text, &value) || value < 0) {
        return false;
    }
    *output = value;
    return true;
}

bool valid_name(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(text[index]);
        if (!(isalnum(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

int terrain_id(const string &text) {
    const char *names[5] = {"plains", "hills", "forest", "coast", "desert"};
    if (text == "all") {
        return 5;
    }
    for (int index = 0; index < 5; index += 1) {
        if (text == names[index]) {
            return index;
        }
    }
    return -1;
}

string terrain_name(int terrain) {
    const char *names[5] = {"plains", "hills", "forest", "coast", "desert"};
    if (terrain >= 0 && terrain < 5) {
        return names[terrain];
    }
    return "all";
}

int score_bonus(int terrain) {
    const int values[5] = {100, 300, 250, 150, 50};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int attack_bonus(int terrain) {
    const int values[5] = {1000, 400, 800, 600, 0};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int defense_bonus(int terrain) {
    const int values[5] = {2000, 4000, 3000, 1000, 0};
    return terrain >= 0 && terrain < 5 ? values[terrain] : 0;
}

int territory_score(int power, int loyalty, int terrain) {
    return power * 3 + loyalty * 2 + score_bonus(terrain);
}

void error(const char *code) {
    cout << "ERR " << code << "\n";
}

}
