#include "app.hpp"

using namespace std;

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

static bool is_alnum_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= 'a' && ch <= 'z';
}

string trim(const string& value) {
    int start = 0;
    int end = static_cast<int>(value.size());
    while (start < end && is_space_char(value[start])) {
        start += 1;
    }
    while (end > start && is_space_char(value[end - 1])) {
        end -= 1;
    }
    return value.substr(start, end - start);
}

string lower_copy(const string& value) {
    string result = value;
    for (size_t index = 0; index < result.size(); index += 1) {
        if (result[index] >= 'A' && result[index] <= 'Z') {
            result[index] = static_cast<char>(result[index] - 'A' + 'a');
        }
    }
    return result;
}

bool is_ascii_printable(const string& value) {
    for (size_t index = 0; index < value.size(); index += 1) {
        int code = static_cast<int>(value[index]);
        if (code < 32 || code > 126 || value[index] == '|') {
            return false;
        }
    }
    return true;
}

bool valid_id(const string& value) {
    if (value.empty() || value.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    if (!is_alnum_char(value[0])) {
        return false;
    }
    for (size_t index = 1; index < value.size(); index += 1) {
        char ch = value[index];
        if (!is_alnum_char(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_text(const string& value) {
    string trimmed = trim(value);
    if (trimmed.empty() || trimmed.size() > static_cast<size_t>(MAX_TEXT_LEN)) {
        return false;
    }
    return is_ascii_printable(trimmed);
}

bool valid_tag(const string& value) {
    if (value.empty() || value.size() > static_cast<size_t>(MAX_TAG_LEN)) {
        return false;
    }
    for (size_t index = 0; index < value.size(); index += 1) {
        char ch = value[index];
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

Token tokenize_line(const string& line) {
    Token token;
    token.ok = false;
    string text = trim(line);
    if (text.empty()) {
        return token;
    }
    size_t pos = 0;
    while (pos < text.size() && text[pos] != ' ' && text[pos] != '\t') {
        pos += 1;
    }
    token.ok = true;
    token.command = text.substr(0, pos);
    for (size_t index = 0; index < token.command.size(); index += 1) {
        if (token.command[index] >= 'a' && token.command[index] <= 'z') {
            token.command[index] = static_cast<char>(token.command[index] - 'a' + 'A');
        }
    }
    token.rest = trim(text.substr(pos));
    return token;
}

bool split_fields(const string& rest, int expected, vector<string>& out) {
    out.clear();
    if (rest.empty()) {
        return false;
    }
    size_t start = 0;
    while (start <= rest.size()) {
        size_t bar = rest.find('|', start);
        if (bar == string::npos) {
            out.push_back(trim(rest.substr(start)));
            break;
        }
        out.push_back(trim(rest.substr(start, bar - start)));
        start = bar + 1;
    }
    return static_cast<int>(out.size()) == expected;
}

ParsedInt parse_int(const string& value, int low, int high) {
    ParsedInt result;
    result.code = BAD_TYPE;
    result.value = 0;
    if (value.empty() || value.size() > 9) {
        return result;
    }
    for (size_t index = 0; index < value.size(); index += 1) {
        if (value[index] < '0' || value[index] > '9') {
            return result;
        }
    }
    int number = atoi(value.c_str());
    if (number < low || number > high) {
        result.code = BAD_RANGE;
        return result;
    }
    result.code = OK;
    result.value = number;
    return result;
}

bool parse_tags(const string& value, vector<string>& out) {
    out.clear();
    if (value == "-" || value.empty()) {
        return true;
    }
    vector<string> pieces;
    size_t start = 0;
    while (start <= value.size()) {
        size_t comma = value.find(',', start);
        if (comma == string::npos) {
            pieces.push_back(value.substr(start));
            break;
        }
        pieces.push_back(value.substr(start, comma - start));
        start = comma + 1;
    }
    if (static_cast<int>(pieces.size()) > MAX_TAGS) {
        return false;
    }
    for (size_t index = 0; index < pieces.size(); index += 1) {
        string tag = lower_copy(trim(pieces[index]));
        if (!valid_tag(tag)) {
            return false;
        }
        if (find(out.begin(), out.end(), tag) == out.end()) {
            out.push_back(tag);
        }
    }
    sort(out.begin(), out.end());
    return true;
}

FieldValue parse_field(const string& field, const string& value) {
    FieldValue result;
    result.code = BAD_TYPE;
    result.number = 0;
    if (field == "title" || field == "author") {
        if (!valid_text(value)) {
            return result;
        }
        result.code = OK;
        result.text = trim(value);
        return result;
    }
    if (field == "year" || field == "pages" || field == "rating") {
        int low = 1000;
        int high = 2100;
        if (field == "pages") {
            low = 1;
            high = 100000;
        } else if (field == "rating") {
            low = 0;
            high = 10000;
        }
        ParsedInt parsed = parse_int(trim(value), low, high);
        result.code = parsed.code;
        result.number = parsed.value;
        return result;
    }
    if (field == "tags") {
        vector<string> tags;
        if (!parse_tags(trim(value), tags)) {
            result.code = BAD_TAG;
            return result;
        }
        result.code = OK;
        result.tags = tags;
        return result;
    }
    return result;
}

QueryParse parse_query(const string& mode, const string& query) {
    QueryParse result;
    result.ok = false;
    result.text = "";
    if (mode != "title" && mode != "author" && mode != "tag" && mode != "any") {
        result.error = ERR_BAD_MODE;
        return result;
    }
    string text = lower_copy(trim(query));
    if (text.empty() || text.size() > static_cast<size_t>(MAX_TEXT_LEN)) {
        result.error = ERR_BAD_VALUE;
        return result;
    }
    if (!is_ascii_printable(text)) {
        result.error = ERR_BAD_VALUE;
        return result;
    }
    result.ok = true;
    result.text = text;
    return result;
}

string code_error(int code) {
    if (code == BAD_RANGE) {
        return ERR_BAD_RANGE;
    }
    return ERR_BAD_VALUE;
}
