#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool all_digits(const string &text) {
    if (text.size() > 1 && (text[0] == '+' || text[0] == '-')) {
        return text.size() > 1 &&
               all_of(text.begin() + 1, text.end(), [](char value) { return isdigit(value) != 0; });
    }
    return !text.empty() &&
           all_of(text.begin(), text.end(), [](char value) { return isdigit(value) != 0; });
}

string lowered(const string &text) {
    string result = text;
    for (char &value : result) {
        value = static_cast<char>(tolower(value));
    }
    return result;
}

bool valid_key(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char value : text) {
        if (!isalnum(value) && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

}  // namespace

vector<string> engine::lex_tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::lex_integer(const string &text, i64 low, i64 high) {
    if (!all_digits(text)) {
        throw CommandError{ErrorCode::Syntax};
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception &) {
        throw CommandError{ErrorCode::Range};
    }
    if (value < low || value > high) {
        throw CommandError{ErrorCode::Range};
    }
    return value;
}

string engine::lex_id(const string &text) {
    if (!valid_key(text)) {
        throw CommandError{ErrorCode::Syntax};
    }
    return text;
}

string engine::lex_title(const string &text) {
    return lex_id(text);
}

string engine::lex_status(const string &text) {
    string value = lowered(text);
    for (char &item : value) {
        item = static_cast<char>(toupper(item));
    }
    if (!dom_valid_status(value)) {
        throw CommandError{ErrorCode::Range};
    }
    return value;
}

FilterSpec engine::lex_filter(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw CommandError{ErrorCode::Syntax};
    }
    FilterSpec spec;
    map<string, bool> seen;
    for (const string &token : tokens) {
        const size_t equal_at = token.find('=');
        if (equal_at == string::npos || token.find('=', equal_at + 1) != string::npos) {
            throw CommandError{ErrorCode::Syntax};
        }
        string key = lowered(token.substr(0, equal_at));
        string value = token.substr(equal_at + 1);
        if (key.empty() || value.empty()) {
            throw CommandError{ErrorCode::Syntax};
        }
        string op = "=";
        if (!key.empty() && key.back() == '>') {
            op = ">=";
            key.pop_back();
        } else if (!key.empty() && key.back() == '<') {
            op = "<=";
            key.pop_back();
        }
        if (seen[key]) {
            throw CommandError{ErrorCode::Syntax};
        }
        seen[key] = true;
        if (key == "status") {
            if (op != "=") {
                throw CommandError{ErrorCode::Syntax};
            }
            spec.status = lex_status(value);
            spec.has_status = true;
        } else if (key == "scheduled") {
            if (op != "=" || (lowered(value) != "yes" && lowered(value) != "no")) {
                throw CommandError{ErrorCode::Syntax};
            }
            spec.scheduled_mode = lowered(value) == "yes" ? 1 : 0;
        } else if (key == "priority") {
            i64 number = lex_integer(value, 0, 100);
            if (op == "=") {
                spec.pmin = number;
                spec.pmax = number;
            } else if (op == ">=") {
                spec.pmin = number;
            } else if (op == "<=") {
                spec.pmax = number;
            } else {
                spec.pmax = number - 1;
            }
        } else if (key == "sort") {
            string sort_key = lowered(value);
            if (op != "=" ||
                (sort_key != "id" && sort_key != "title" && sort_key != "priority" &&
                    sort_key != "duration" && sort_key != "start")) {
                throw CommandError{ErrorCode::Syntax};
            }
            spec.sort_key = sort_key;
        } else if (key == "order") {
            string order = lowered(value);
            if (op != "=" || (order != "asc" && order != "desc")) {
                throw CommandError{ErrorCode::Syntax};
            }
            spec.descending = order == "desc";
        } else if (key == "limit") {
            if (op != "=") {
                throw CommandError{ErrorCode::Syntax};
            }
            spec.limit = lex_integer(value, 1, 100);
        } else {
            throw CommandError{ErrorCode::Syntax};
        }
    }
    return spec;
}
