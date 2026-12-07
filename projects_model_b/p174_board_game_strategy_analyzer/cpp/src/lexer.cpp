#include "common.hpp"
using namespace std;
namespace engine {
i64 asInt(const string& text) {
    if (text.empty()) throw EngineError("ERR ARG");
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw EngineError("ERR ARG");
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) throw EngineError("ERR ARG");
    }
    try {
        return stoll(text);
    } catch (const exception&) {
        throw EngineError("ERR ARG");
    }
}
Fields parseFields(const vector<string>& tokens) {
    Fields fields;
    for (const string& token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) throw EngineError("ERR SYNTAX");
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return tolower(c); });
        if (fields.find(key) != fields.end()) throw EngineError("ERR SYNTAX");
        fields[key] = value;
    }
    return fields;
}
Fields parseLine(const string& line, string& verb) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) {
        verb.clear();
        return Fields{};
    }
    verb = parts.front();
    transform(verb.begin(), verb.end(), verb.begin(), [](unsigned char c) { return toupper(c); });
    parts.erase(parts.begin());
    return parseFields(parts);
}
void requireFields(const Fields& fields, const vector<string>& names) {
    for (const auto& entry : fields) {
        if (find(names.begin(), names.end(), entry.first) == names.end()) throw EngineError("ERR ARG");
    }
    for (const string& name : names) {
        if (fields.find(name) == fields.end()) throw EngineError("ERR ARG");
    }
}
}
