#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::lexSplit(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    return parts;
}

string engine::lexUpper(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

void engine::lexParseKv(const vector<string> &args, initializer_list<const char *> allowed,
                        KeyValues &out) {
    set<string> keys;
    for (const char *item : allowed) keys.insert(item);
    for (const string &token : args) {
        size_t split = token.find('=');
        if (split == string::npos) throw runtime_error("SYNTAX");
        string key = token.substr(0, split);
        if (keys.count(key) == 0 || out.data.count(key) != 0) throw runtime_error("ARG");
        out.data[key] = token.substr(split + 1);
    }
}

string engine::lexGet(const KeyValues &kv, const string &key) {
    auto found = kv.data.find(key);
    return found == kv.data.end() ? "" : found->second;
}

string engine::lexDecodeId(const string &text) {
    if (text.empty() || text.size() > 16) throw runtime_error("SYNTAX");
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw runtime_error("SYNTAX");
        }
    }
    return text;
}

i64 engine::lexDecodeInt(const string &text, i64 low, i64 high) {
    if (text.empty()) throw runtime_error("SYNTAX");
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) throw runtime_error("SYNTAX");
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) throw runtime_error("SYNTAX");
    }
    i64 value = stoll(text);
    if (value < low || value > high) throw runtime_error("ARG");
    return value;
}

Mode engine::lexDecodeMode(const string &text) {
    if (text == "fastest") return Mode::Fastest;
    if (text == "shortest") return Mode::Shortest;
    if (text == "balanced") return Mode::Balanced;
    throw runtime_error("ARG");
}

string engine::modeName(Mode mode) {
    if (mode == Mode::Shortest) return "shortest";
    if (mode == Mode::Balanced) return "balanced";
    return "fastest";
}
