#include "common.hpp"

namespace engine {

using namespace std;

optional<string> clean_line(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        --end;
    }
    if (begin == end || raw[begin] == '#') {
        return nullopt;
    }
    return raw.substr(begin, end - begin);
}

vector<string> tokenize(const string &text) {
    istringstream input(text);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Decoded decode_int(const string &token) {
    if (token.empty()) {
        return {false, 0, Status::BadArg};
    }
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        ++pos;
    }
    if (pos >= token.size() || token.size() - pos > 12) {
        return {false, 0, Status::BadArg};
    }
    i64 value = 0;
    for (; pos < token.size(); ++pos) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return {false, 0, Status::BadArg};
        }
        value = value * 10 + (ch - '0');
    }
    return {true, negative ? -value : value, Status::Ok};
}

Decoded decode_range(const string &token, i64 low, i64 high) {
    Decoded decoded = decode_int(token);
    if (!decoded.ok || decoded.value < low || decoded.value > high) {
        return {false, 0, Status::BadArg};
    }
    return decoded;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool alpha = isalnum(static_cast<unsigned char>(ch)) != 0;
        if (!alpha && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_category(const string &token) {
    return token == "WARM" || token == "COOL" || token == "MONO" || token == "VIVID";
}

}  // namespace engine
