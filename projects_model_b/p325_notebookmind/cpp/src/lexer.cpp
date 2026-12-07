#include "common.hpp"
using namespace std;
using namespace engine;

Line engine::lex_line(const string& text) {
    Line line;
    istringstream stream(text);
    string word;
    vector<string> words;
    while (stream >> word) {
        words.push_back(word);
    }
    if (words.empty()) {
        line.syntactic = true;
        return line;
    }
    line.verb = words[0];
    for (char& ch : line.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t i = 1; i < words.size(); ++i) {
        const string& token = words[i];
        const size_t cut = token.find('=');
        if (cut == string::npos || cut == 0 || cut + 1 == token.size()) {
            line.syntactic = true;
            line.fields.clear();
            return line;
        }
        const string key = token.substr(0, cut);
        for (char ch : key) {
            if (static_cast<unsigned char>(ch) > 127) {
                line.syntactic = true;
                line.fields.clear();
                return line;
            }
        }
        string lower = key;
        for (char& ch : lower) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        line.fields.push_back(Field{lower, token.substr(cut + 1)});
    }
    return line;
}

bool engine::gather_fields(const vector<Field>& fields,
                           const vector<string>& allowed,
                           map<string, string>& out) {
    set<string> keys(allowed.begin(), allowed.end());
    for (const Field& field : fields) {
        if (keys.count(field.key) == 0 || out.count(field.key) != 0) {
            return false;
        }
        out[field.key] = field.value;
    }
    return true;
}

Status engine::parse_int(const string& text, i64& value) {
    if (text.empty()) {
        return Status::BadArg;
    }
    const bool negative = text[0] == '-';
    const string body = negative ? text.substr(1) : text;
    if (body.empty() || body.size() > 9) {
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    value = negative ? -parsed : parsed;
    return Status::Ok;
}

static bool alpha_numeric_id_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool engine::valid_id(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > ID_MAX) {
        return false;
    }
    for (char ch : text) {
        if (!alpha_numeric_id_char(ch)) {
            return false;
        }
    }
    return true;
}

bool engine::valid_label(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > LABEL_MAX) {
        return false;
    }
    for (char ch : text) {
        if (!alpha_numeric_id_char(ch)) {
            return false;
        }
    }
    return true;
}

bool engine::in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

string engine::err_line(const string& code, const string& detail) {
    if (detail.empty()) {
        return "ERR " + code;
    }
    return "ERR " + code + " " + detail;
}
