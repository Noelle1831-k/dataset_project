#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::status_code(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Syntax: return "SYNTAX";
        case Status::Full: return "FULL";
    }
    return "BAD_ARG";
}

Lexed engine::lex_line(const string &line) {
    const size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) throw LexError("SYNTAX");
    const size_t last = line.find_last_not_of(" \t\r\n");
    string text = line.substr(first, last - first + 1);
    istringstream stream(text);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) throw LexError("SYNTAX");
    string command = parts[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (!all_of(command.begin(), command.end(), [](unsigned char ch) { return isalpha(ch); })) {
        throw LexError("SYNTAX");
    }
    return Lexed{command, vector<string>(parts.begin() + 1, parts.end())};
}

map<string, string> engine::parse_pairs(const vector<string> &fields) {
    map<string, string> result;
    for (const string &field : fields) {
        const size_t eq = field.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 >= field.size() ||
            field.find('=', eq + 1) != string::npos) {
            throw LexError("SYNTAX");
        }
        string key = field.substr(0, eq);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (result.count(key)) throw LexError("SYNTAX");
        result[key] = field.substr(eq + 1);
    }
    return result;
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    if (text.empty()) throw LexError("BAD_ARG");
    const size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw LexError("BAD_ARG");
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) throw LexError("BAD_ARG");
    }
    i64 value = 0;
    try {
        value = static_cast<i64>(stoll(text));
    } catch (const exception &) {
        throw LexError("BAD_ARG");
    }
    if (value < low || value > high) throw LexError("BAD_ARG");
    return value;
}

string engine::decode_id(const string &text) {
    if (text.size() < 1 || text.size() > 16) throw LexError("BAD_ARG");
    for (unsigned char ch : text) {
        if (!isalnum(ch) && ch != '-' && ch != '_') throw LexError("BAD_ARG");
    }
    return text;
}

vector<i64> engine::decode_values(const string &text) {
    vector<string> chunks;
    size_t start = 0;
    while (true) {
        const size_t comma = text.find(',', start);
        chunks.push_back(text.substr(start, comma == string::npos ? string::npos : comma - start));
        if (comma == string::npos) break;
        start = comma + 1;
    }
    if (chunks.size() < 1 || chunks.size() > 32) throw LexError("BAD_ARG");
    vector<i64> values;
    for (const string &chunk : chunks) values.push_back(decode_int(chunk, 0, 1000000));
    return values;
}
