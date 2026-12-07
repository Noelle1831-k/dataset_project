#include "app.hpp"

namespace city {

const int COST[5] = {1000, 1500, 2000, 500, 100};
const int UPKEEP[5] = {10, 12, 15, 5, 2};
const char *TYPE_NAMES[5] = {"RES", "COM", "IND", "PARK", "ROAD"};

bool parseIntStrict(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    int pos = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    int length = static_cast<int>(text.size());
    if (pos >= length) {
        return false;
    }
    long long acc = 0;
    while (pos < length) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > INT_MAX_VALUE) {
            return false;
        }
        pos = pos + 1;
    }
    value = static_cast<int>(acc) * sign;
    return true;
}

int parseType(const string &text) {
    for (int i = 0; i < 5; i = i + 1) {
        if (text == TYPE_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}

string formatErr(const string &code) {
    return "ERR " + code;
}

string joinFields(const vector<string> &parts) {
    string out = "";
    for (int i = 0; i < static_cast<int>(parts.size()); i = i + 1) {
        if (i > 0) {
            out = out + " ";
        }
        out = out + parts[i];
    }
    return out;
}

}  // namespace city
