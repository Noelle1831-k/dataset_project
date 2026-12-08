#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::decode_int(const string &text) {
    if (text.empty()) throw Fault(Status::BadArg);
    size_t start = (text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw Fault(Status::BadArg);
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') throw Fault(Status::BadArg);
        value = value * 10 + (text[i] - '0');
        if (value > 2000000000LL) throw Fault(Status::BadArg);
    }
    return start == 1 ? -value : value;
}

string engine::decode_text(const string &text, size_t max_len) {
    if (text.empty() || text.size() > max_len) throw Fault(Status::BadArg);
    for (char ch : text) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) throw Fault(Status::BadArg);
    }
    return text;
}

bool engine::tokenize_line(const string &line, Lexed &out) {
    std::istringstream stream(line);
    string command;
    if (!(stream >> command)) return false;
    for (char ch : command) {
        if (!std::isalpha(static_cast<unsigned char>(ch))) throw Fault(Status::Syntax);
    }
    out.command = command;
    out.fields.clear();
    for (char &ch : out.command) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    string token;
    while (stream >> token) {
        if (std::count(token.begin(), token.end(), '=') != 1) throw Fault(Status::Syntax);
        size_t at = token.find('=');
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || value.empty()) throw Fault(Status::Syntax);
        for (char ch : key) {
            if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_')) throw Fault(Status::Syntax);
            if (ch >= 'A' && ch <= 'Z') throw Fault(Status::Syntax);
        }
        if (out.fields.count(key) != 0) throw Fault(Status::Syntax);
        out.fields[key] = value;
    }
    return true;
}

void engine::require_keys(const map<string, string> &fields,
                          const vector<string> &required,
                          const vector<string> &optional) {
    for (const string &key : required) {
        if (fields.count(key) == 0) throw Fault(Status::BadArg);
    }
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &key : required) known = known || entry.first == key;
        for (const string &key : optional) known = known || entry.first == key;
        if (!known) throw Fault(Status::BadArg);
    }
}
