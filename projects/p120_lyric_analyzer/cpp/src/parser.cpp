#include "app.hpp"

using namespace std;

namespace parser {

vector<string> split_fields(const string &line) {
    vector<string> fields;
    istringstream input(line);
    string token;
    while (input >> token) {
        fields.push_back(token);
    }
    return fields;
}

string upper_ascii(const string &value) {
    string result = value;
    for (size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

string normalize_token(const string &raw) {
    string output;
    for (size_t index = 0; index < raw.size(); index += 1) {
        char ch = raw[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '\'') {
            output.push_back(ch);
        }
    }
    return output;
}

vector<string> normalize_words(const vector<string> &parts) {
    vector<string> words;
    for (size_t index = 0; index < parts.size(); index += 1) {
        string token = normalize_token(parts[index]);
        if (!token.empty()) {
            words.push_back(token);
        }
    }
    return words;
}

string join_words(const vector<string> &words) {
    string output;
    for (size_t index = 0; index < words.size(); index += 1) {
        if (index > 0) {
            output.push_back(' ');
        }
        output += words[index];
    }
    return output;
}

bool parse_integer(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    int total = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > INT_LIMIT) {
            return false;
        }
    }
    value = token[0] == '-' ? -total : total;
    return true;
}

bool positive_int(const string &token, int &value) {
    int parsed = 0;
    if (!parse_integer(token, parsed) || parsed <= 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_id(const string &value) {
    if (value.empty() || value.size() > 24) {
        return false;
    }
    for (size_t index = 0; index < value.size(); index += 1) {
        char ch = value[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

}
