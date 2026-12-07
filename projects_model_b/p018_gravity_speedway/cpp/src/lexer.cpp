#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::parse_integer(const string &text, i64 minimum, i64 maximum, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        ++pos;
    }
    if (pos == text.size()) {
        return false;
    }
    i64 value = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 1000000000LL) {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < minimum || value > maximum) {
        return false;
    }
    out = value;
    return true;
}

bool engine::valid_identifier(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '-' && ch != '_') {
            return false;
        }
    }
    return true;
}

string engine::trim_copy(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(begin, end - begin);
}

vector<string> engine::tokenize_line(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

LexResult engine::decode_fields(const vector<string> &tokens) {
    LexResult result;
    result.ok = true;
    for (const string &token : tokens) {
        size_t separator = token.find('=');
        if (separator == string::npos || separator == 0 || separator + 1 == token.size() ||
            token.find('=', separator + 1) != string::npos) {
            result.ok = false;
            result.error = "ERR SYNTAX";
            return result;
        }
        string key = token.substr(0, separator);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.fields.find(key) != result.fields.end()) {
            result.ok = false;
            result.error = "ERR SYNTAX";
            return result;
        }
        result.fields[key] = token.substr(separator + 1);
    }
    return result;
}

string engine::validate_fields(const map<string, string> &fields,
                               const vector<string> &allowed,
                               const vector<string> &required) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return "ERR BAD_ARG";
        }
    }
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) {
            return "ERR BAD_ARG";
        }
    }
    return "";
}

bool engine::canonical_choice(const string &value, const vector<string> &choices,
                              string &out) {
    string upper = value;
    for (char &ch : upper) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (find(choices.begin(), choices.end(), upper) == choices.end()) {
        return false;
    }
    out = upper;
    return true;
}
