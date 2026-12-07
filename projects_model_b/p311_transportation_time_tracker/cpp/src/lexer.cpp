#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string lowerText(const string &value) {
    string copy = value;
    for (char &ch : copy) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return copy;
}

bool integerToken(const string &value, i64 &number) {
    if (value.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (value[index] == '+' || value[index] == '-') {
        negative = value[index] == '-';
        ++index;
    }
    if (index == value.size()) {
        return false;
    }
    number = 0;
    for (; index < value.size(); ++index) {
        if (value[index] < '0' || value[index] > '9') {
            return false;
        }
        number = number * 10 + (value[index] - '0');
        if (number > 1000000000000000LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    return true;
}

} // namespace

bool lex::splitLine(const string &line, string &command, vector<string> &tokens) {
    command.clear();
    tokens.clear();
    string cleaned;
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            cleaned.push_back(ch);
        }
    }
    if (cleaned.empty()) {
        return false;
    }
    size_t begin = 0;
    while (begin < line.size()) {
        while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
            ++begin;
        }
        size_t end = begin;
        while (end < line.size() && !isspace(static_cast<unsigned char>(line[end]))) {
            ++end;
        }
        if (begin < end) {
            tokens.push_back(line.substr(begin, end - begin));
        }
        begin = end;
    }
    if (tokens.empty()) {
        return false;
    }
    command = lowerText(tokens.front());
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    tokens.erase(tokens.begin());
    return true;
}

bool lex::parseFields(const vector<string> &tokens, vector<Field> &fields, string &error) {
    fields.clear();
    if (tokens.size() > 20) {
        error = "ERR SYNTAX too_many_fields";
        return false;
    }
    for (const string &token : tokens) {
        size_t cut = token.find('=');
        if (cut == string::npos || cut == 0 || cut + 1 == token.size()) {
            error = "ERR SYNTAX token=" + token;
            return false;
        }
        Field field{lowerText(token.substr(0, cut)), token.substr(cut + 1)};
        for (const Field &existing : fields) {
            if (existing.key == field.key) {
                error = "ERR ARG duplicate=" + field.key;
                return false;
            }
        }
        fields.push_back(field);
    }
    return true;
}

string lex::checkAllowed(const vector<Field> &fields, const vector<string> &allowed) {
    for (const Field &field : fields) {
        if (find(allowed.begin(), allowed.end(), field.key) == allowed.end()) {
            return "ERR ARG key=" + field.key;
        }
    }
    return "";
}

string lex::requireFields(const vector<Field> &fields, const vector<string> &required) {
    for (const string &key : required) {
        bool found = false;
        for (const Field &field : fields) {
            if (field.key == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "ERR ARG key=" + key;
        }
    }
    return "";
}

bool lex::parseInteger(const string &value, const string &key, i64 low, i64 high,
                       i64 &out, string &error) {
    i64 number = 0;
    if (!integerToken(value, number)) {
        error = "ERR TYPE key=" + key;
        return false;
    }
    if (number < low || number > high) {
        error = "ERR RANGE key=" + key;
        return false;
    }
    out = number;
    return true;
}

bool lex::parseIdentifier(const string &value, string &out, string &error) {
    if (value.empty() || value.size() > 24) {
        error = "ERR ARG key=id";
        return false;
    }
    for (size_t index = 0; index < value.size(); ++index) {
        unsigned char ch = static_cast<unsigned char>(value[index]);
        if (isalnum(ch)) {
            continue;
        }
        if (index > 0 && (ch == '_' || ch == '-')) {
            continue;
        }
        error = "ERR ARG key=id";
        return false;
    }
    out = value;
    return true;
}

bool lex::parseEnum(const string &value, const vector<string> &allowed,
                    const string &key, string &out, string &error) {
    string lowered = lowerText(value);
    if (find(allowed.begin(), allowed.end(), lowered) == allowed.end()) {
        error = "ERR TYPE key=" + key;
        return false;
    }
    out = lowered;
    return true;
}
