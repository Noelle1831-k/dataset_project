#include "common.hpp"

namespace engine {
using namespace std;

bool lexIsUpperWord(const std::string &text) {
    if (text.empty()) return false;
    for (char ch : text) {
        if (ch < 'A' || ch > 'Z') return false;
    }
    return true;
}

static string trimLine(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) begin += 1;
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) end -= 1;
    return line.substr(begin, end - begin);
}

Status lexDecode(const string &line, string &command, Fields &fields) {
    command.clear();
    fields.clear();
    string text = trimLine(line);
    if (text.empty()) return Status::Ok;
    vector<string> tokens;
    istringstream stream(text);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
        if (tokens.size() > 16) return Status::Syntax;
    }
    if (!lexIsUpperWord(tokens[0])) return Status::Syntax;
    command = tokens[0];
    for (size_t index = 1; index < tokens.size(); index += 1) {
        token = tokens[index];
        size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size()) return Status::Syntax;
        string key = token.substr(0, equal);
        string raw = token.substr(equal + 1);
        if (key.empty()) return Status::Syntax;
        for (char ch : key) {
            if (ch < 'a' || ch > 'z') return Status::Syntax;
        }
        if (fields.count(key) || fields.size() >= 8) return Status::Syntax;
        fields[key] = raw;
    }
    return Status::Ok;
}

i64 lexInteger(const string &raw) {
    if (raw.empty() || raw.size() > 9) throw DomainError("BAD_ARG", "integer required");
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw DomainError("BAD_ARG", "integer required");
    }
    i64 value = stoll(raw);
    if (value > 1000000) throw DomainError("BAD_ARG", "integer too large");
    return value;
}
} // namespace engine
