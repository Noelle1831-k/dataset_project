#include "common.hpp"

#include <cctype>
#include <cerrno>

using namespace std;
using namespace engine;

vector<string> engine::split_tokens(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::parse_int(const string& text, int low, int high, int& value) {
    if (text.empty()) {
        return false;
    }
    errno = 0;
    char* end = nullptr;
    const long parsed = strtol(text.c_str(), &end, 10);
    if (errno != 0 || end != text.c_str() + text.size()) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool engine::valid_id(const string& text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char character : text) {
        if (!(isalnum(static_cast<unsigned char>(character))
              || character == '_' || character == '-')) {
            return false;
        }
    }
    return true;
}

string engine::lower_word(const string& text) {
    string lowered = text;
    for (char& character : lowered) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return lowered;
}
