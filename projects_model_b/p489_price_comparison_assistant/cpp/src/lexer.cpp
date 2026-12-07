#include "common.hpp"

using namespace std;

namespace engine {
namespace lex {

static bool identChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

vector<string> tokenize(const string &line) {
    string trimmed = line;
    while (!trimmed.empty() &&
           isspace(static_cast<unsigned char>(trimmed.front()))) {
        trimmed.erase(trimmed.begin());
    }
    while (!trimmed.empty() &&
           isspace(static_cast<unsigned char>(trimmed.back()))) {
        trimmed.pop_back();
    }
    vector<string> tokens;
    istringstream stream(trimmed);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string normalizeCommand(const string &raw) {
    string result = raw;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool parseInt(const string &raw, i64 &value) {
    if (raw.empty() || raw.size() > 12) {
        return false;
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        return false;
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
    }
    try {
        value = stoll(raw);
    } catch (...) {
        return false;
    }
    return true;
}

bool splitPair(const string &token, string &key, string &value) {
    const size_t index = token.find('=');
    if (index == string::npos || index == 0 || index + 1 == token.size() ||
        token.find('=', index + 1) != string::npos) {
        return false;
    }
    key = token.substr(0, index);
    value = token.substr(index + 1);
    return true;
}

bool validIdent(const string &raw, size_t maxLen) {
    if (raw.empty() || raw.size() > maxLen) {
        return false;
    }
    for (char ch : raw) {
        if (!identChar(ch)) {
            return false;
        }
    }
    return true;
}

bool tokenBudgetOk(const vector<string> &tokens) {
    return !tokens.empty() && tokens.size() <= 32;
}

}  // namespace lex
}  // namespace engine
