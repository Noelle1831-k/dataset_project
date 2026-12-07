#include "app.hpp"

#include <cctype>

using namespace std;

namespace parser {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    int index = 0;
    int length = (int)line.size();
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

string upper(const string &token) {
    string result = token;
    for (int i = 0; i < (int)result.size(); i += 1) {
        result[i] = (char)toupper((unsigned char)result[i]);
    }
    return result;
}

bool parse_int(const string &token, int &value) {
    if (token.empty() || token == "+" || token == "-") {
        return false;
    }
    int sign = 1;
    int index = 0;
    if (token[0] == '-' || token[0] == '+') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
        if (index == (int)token.size()) {
            return false;
        }
    }
    long long total = 0;
    while (index < (int)token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    value = sign * (int)total;
    return true;
}

bool parse_bounded(const string &token, int low, int high, int &value) {
    int parsed = 0;
    if (!parse_int(token, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

}
