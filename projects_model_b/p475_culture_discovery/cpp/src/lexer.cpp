#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_name(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Conflict: return "CONFLICT";
        case Status::Range: return "RANGE";
        case Status::Empty: return "EMPTY";
        case Status::Unknown: return "UNKNOWN";
        case Status::Ok: break;
    }
    return "";
}

bool engine::lex_parse(const std::string& line, std::string& command, Fields& fields) {
    command.clear();
    fields.clear();
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        return true;
    }
    command = tokens[0];
    for (char& letter : command) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& part = tokens[index];
        size_t split = part.find('=');
        if (split == string::npos || split == 0 || split + 1 == part.size()) {
            return false;
        }
        string key = part.substr(0, split);
        string value = part.substr(split + 1);
        if (fields.count(key) != 0) {
            return false;
        }
        fields[key] = value;
    }
    return true;
}

bool engine::lex_check_keys(const Fields& fields, initializer_list<const char*> allowed) {
    for (const auto& entry : fields) {
        bool known = false;
        for (const char* key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool engine::lex_slug(const std::string& text, std::size_t width, std::string& output) {
    if (text.empty() || text.size() > width) {
        return false;
    }
    for (char letter : text) {
        bool digit = letter >= '0' && letter <= '9';
        bool upper = letter >= 'A' && letter <= 'Z';
        bool lower = letter >= 'a' && letter <= 'z';
        if (!(digit || upper || lower || letter == '_' || letter == '-')) {
            return false;
        }
    }
    output = text;
    return true;
}

bool engine::lex_int(const std::string& text, i64 minimum, i64 maximum, i64& output) {
    if (text.empty() || text[0] == '+') {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    try {
        output = stoll(text);
    } catch (const exception&) {
        return false;
    }
    return output >= minimum && output <= maximum;
}

bool engine::lex_tags(const std::string& text, std::vector<std::string>& output) {
    output.clear();
    if (text == "-") {
        return true;
    }
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = text.find(',', start);
        parts.push_back(text.substr(start, comma - start));
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (parts.size() > 4) {
        return false;
    }
    for (const string& part : parts) {
        string tag;
        if (!lex_slug(part, 12, tag) || tag == "-") {
            return false;
        }
        if (find(output.begin(), output.end(), tag) != output.end()) {
            return false;
        }
        output.push_back(tag);
    }
    return true;
}
