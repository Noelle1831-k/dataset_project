#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::tokenize(const string& line, vector<string>& tokens) {
    tokens.clear();
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return !tokens.empty();
}

Status engine::parse_fields(const vector<string>& tokens, size_t start,
                            const vector<string>& allowed, Fields& fields,
                            string& error) {
    fields.clear();
    for (size_t index = start; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        const size_t separator = token.find('=');
        if (separator == string::npos || token.find('=', separator + 1) != string::npos) {
            error = "ERR SYNTAX";
            return Status::BadArg;
        }
        const string key = token.substr(0, separator);
        const string value = token.substr(separator + 1);
        if (key.empty() || value.empty() || has_field(fields, key)) {
            error = "ERR ARG";
            return Status::BadArg;
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            error = "ERR ARG";
            return Status::BadArg;
        }
        fields.push_back(Field{key, value});
    }
    return Status::Ok;
}

bool engine::field_value(const Fields& fields, const string& key, string& value) {
    for (const Field& field : fields) {
        if (field.key == key) {
            value = field.value;
            return true;
        }
    }
    return false;
}

bool engine::has_field(const Fields& fields, const string& key) {
    for (const Field& field : fields) {
        if (field.key == key) return true;
    }
    return false;
}

Status engine::parse_integer(const string& text, i64 low, i64 high, i64& value,
                             string& error) {
    if (text.empty()) {
        error = "ERR TYPE";
        return Status::BadArg;
    }
    size_t index = 0;
    int sign = 1;
    if (text[index] == '+' || text[index] == '-') {
        if (text[index] == '-') sign = -1;
        ++index;
    }
    if (index == text.size()) {
        error = "ERR TYPE";
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            error = "ERR TYPE";
            return Status::BadArg;
        }
        parsed = parsed * 10 + (text[index] - '0');
        if (parsed > 4000000000LL) {
            error = "ERR RANGE";
            return Status::BadArg;
        }
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        error = "ERR RANGE";
        return Status::BadArg;
    }
    value = parsed;
    return Status::Ok;
}

bool engine::valid_id(const string& text) {
    if (text.empty() || text.size() > 12) return false;
    for (char character : text) {
        if (!isalnum(static_cast<unsigned char>(character)) && character != '-'
            && character != '_') return false;
    }
    return true;
}

bool engine::valid_text(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) return false;
    for (char character : text) {
        const unsigned char code = static_cast<unsigned char>(character);
        if (code < 32 || code > 126 || character == '=') return false;
    }
    return true;
}
