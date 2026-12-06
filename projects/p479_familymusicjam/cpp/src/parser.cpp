#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    int len = (int)line.size();
    int pos = 0;
    while (pos < len) {
        while (pos < len && isSpaceChar(line[pos])) {
            pos++;
        }
        if (pos >= len) {
            break;
        }
        string token = "";
        while (pos < len && !isSpaceChar(line[pos])) {
            token.push_back(line[pos]);
            pos++;
        }
        tokens.push_back(token);
    }
    return tokens;
}

bool isLetterChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return false;
}

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isAlnumChar(char ch) {
    return isLetterChar(ch) || isDigitChar(ch);
}

bool isIntToken(const string &tok) {
    int len = (int)tok.size();
    if (len == 0 || len > 9) {
        return false;
    }
    int pos = 0;
    if (tok[0] == '-') {
        pos = 1;
    }
    if (pos >= len) {
        return false;
    }
    for (int i = pos; i < len; i++) {
        if (!isDigitChar(tok[i])) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const string &tok, long long &out) {
    if (!isIntToken(tok)) {
        return false;
    }
    long long value = 0;
    int pos = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        pos = 1;
    }
    while (pos < (int)tok.size()) {
        value = value * 10 + (tok[pos] - '0');
        pos++;
    }
    out = negative ? -value : value;
    return true;
}

bool parseBounded(const string &tok, int low, int high, int &out) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    out = (int)value;
    return true;
}

string toLower(const string &text) {
    string out = "";
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            out.push_back((char)(ch - 'A' + 'a'));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

bool isInstrument(const string &tok) {
    string key = toLower(tok);
    if (key == "piano" || key == "drums" || key == "guitar") {
        return true;
    }
    if (key == "bass" || key == "flute" || key == "strings") {
        return true;
    }
    return false;
}

bool isField(const string &tok) {
    if (tok == "instrument" || tok == "tempo" || tok == "start") {
        return true;
    }
    if (tok == "duration" || tok == "volume" || tok == "muted") {
        return true;
    }
    return false;
}

bool validId(const string &tok) {
    int len = (int)tok.size();
    if (len < 1 || len > 16) {
        return false;
    }
    if (!isLetterChar(tok[0])) {
        return false;
    }
    for (int i = 1; i < len; i++) {
        char ch = tok[i];
        if (isAlnumChar(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

}  // namespace jam
