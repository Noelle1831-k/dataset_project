#include "common.hpp"
namespace engine {
using namespace std;

string errorCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Limit: return "LIMIT";
        case Status::Unknown: return "UNKNOWN";
        case Status::Syntax: return "SYNTAX";
        default: return "ARG";
    }
}

FieldMap parseFields(const std::string& line, string& verb, bool& present) {
    string text = line;
    text.erase(text.begin(), find_if(text.begin(), text.end(), [](char ch) { return !isspace(static_cast<unsigned char>(ch)); }));
    text.erase(find_if(text.rbegin(), text.rend(), [](char ch) { return !isspace(static_cast<unsigned char>(ch)); }).base(), text.end());
    present = !text.empty();
    FieldMap fields;
    verb.clear();
    if (!present) {
        return fields;
    }
    istringstream stream(text);
    string token;
    stream >> token;
    verb = token;
    transform(verb.begin(), verb.end(), verb.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    while (stream >> token) {
        size_t first = token.find('=');
        if (first == string::npos || first == 0 || first + 1 == token.size() || token.find('=', first + 1) != string::npos) {
            throw Error(Status::Syntax);
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        transform(key.begin(), key.end(), key.begin(), [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (fields.has(key)) {
            throw Error(Status::BadArg);
        }
        fields.values[key] = value;
    }
    return fields;
}

string textArg(const FieldMap& fields, const string& name, bool required, size_t limit) {
    if (!fields.has(name)) {
        if (required) throw Error(Status::BadArg);
        return "";
    }
    const string& value = fields.values.at(name);
    if (value.size() > limit) throw Error(Status::BadArg);
    for (char ch : value) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') throw Error(Status::BadArg);
    }
    return value;
}

i64 intArg(const FieldMap& fields, const string& name, i64 low, i64 high, bool required, i64 fallback) {
    if (!fields.has(name)) {
        if (required) throw Error(Status::BadArg);
        return fallback;
    }
    const string& value = fields.values.at(name);
    if (value.empty()) throw Error(Status::BadArg);
    i64 number = 0;
    for (char ch : value) {
        if (ch < '0' || ch > '9') throw Error(Status::BadArg);
        number = number * 10 + (ch - '0');
        if (number > high) throw Error(Status::BadArg);
    }
    if (number < low) throw Error(Status::BadArg);
    return number;
}

string allowedArg(const FieldMap& fields, const string& name, const vector<string>& allowed, bool required) {
    if (!fields.has(name)) {
        if (required) throw Error(Status::BadArg);
        return "";
    }
    string value = fields.values.at(name);
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) throw Error(Status::BadArg);
    return value;
}

void rejectUnknown(const FieldMap& fields, initializer_list<const char*> allowed) {
    for (const auto& item : fields.values) {
        bool known = false;
        for (const char* name : allowed) {
            if (item.first == name) { known = true; break; }
        }
        if (!known) throw Error(Status::BadArg);
    }
}

} // namespace engine
