#include "common.hpp"
using namespace std;
namespace engine {
string trim(const string &value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}
bool validId(const string &value) {
    if (value.empty() || value.size() > 16) return false;
    for (char ch : value) if (!(islower(static_cast<unsigned char>(ch)) || isdigit(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) return false;
    return true;
}
bool validFaction(const string &value) {
    if (value.empty() || value.size() > 16) return false;
    for (char ch : value) if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) return false;
    return true;
}
i64 decodeInt(const string &raw) {
    if (raw.empty() || raw == "-" || raw == "+" || raw.size() > 12) throw ProtocolError(StatusCode::BadArg);
    const size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) throw ProtocolError(StatusCode::BadArg);
    for (size_t i = start; i < raw.size(); ++i) if (!isdigit(static_cast<unsigned char>(raw[i]))) throw ProtocolError(StatusCode::BadArg);
    try {
        return stoll(raw);
    } catch (const exception &) {
        throw ProtocolError(StatusCode::BadArg);
    }
}
ParsedLine parseLine(const string &raw) {
    const string text = trim(raw);
    if (text.size() > 512) throw ProtocolError(StatusCode::Syntax);
    vector<string> words;
    string word;
    for (char ch : text) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!word.empty()) { words.push_back(word); word.clear(); }
        } else word.push_back(ch);
    }
    if (!word.empty()) words.push_back(word);
    if (words.empty() || words[0].find('=') != string::npos) throw ProtocolError(StatusCode::Syntax);
    for (char ch : words[0]) if (!isalpha(static_cast<unsigned char>(ch))) throw ProtocolError(StatusCode::Syntax);
    ParsedLine parsed;
    parsed.verb = words[0];
    for (char &ch : parsed.verb) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t i = 1; i < words.size(); ++i) {
        const string &token = words[i];
        if (std::count(token.begin(), token.end(), '=') != 1) throw ProtocolError(StatusCode::Syntax);
        const size_t split = token.find('=');
        const string key = token.substr(0, split), value = token.substr(split + 1);
        if (key.empty() || key.size() > 16 || value.empty()) throw ProtocolError(StatusCode::BadArg);
        for (char ch : key) if (!(islower(static_cast<unsigned char>(ch)) || ch == '_')) throw ProtocolError(StatusCode::BadArg);
        if (parsed.pairs.count(key) || parsed.pairs.size() >= 12) throw ProtocolError(StatusCode::BadArg);
        parsed.pairs[key] = value;
    }
    return parsed;
}
} // namespace engine
