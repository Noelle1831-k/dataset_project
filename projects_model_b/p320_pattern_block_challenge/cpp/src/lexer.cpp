#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static string trim(const string& input) {
    size_t begin = 0;
    while (begin < input.size() && isspace(static_cast<unsigned char>(input[begin]))) begin++;
    size_t end = input.size();
    while (end > begin && isspace(static_cast<unsigned char>(input[end - 1]))) end--;
    return input.substr(begin, end - begin);
}

static const vector<string>* keysFor(const string& command) {
    static const map<string, vector<string>> allowed = {
        {"INIT", {"level"}},
        {"PLACE", {"id", "kind", "rot", "row", "col"}},
        {"MOVE", {"id", "row", "col", "rot"}},
        {"REMOVE", {"id"}},
        {"UNDO", {"steps"}},
        {"REPORT", {"kind", "status", "sort", "limit", "hint"}},
        {"EXIT", {}},
        {"QUIT", {}},
    };
    auto found = allowed.find(command);
    return found == allowed.end() ? nullptr : &found->second;
}

bool Args::has(const string& key) const {
    return values.find(key) != values.end();
}

const string& Args::at(const string& key) const {
    return values.at(key);
}

optional<Parsed> tokenizeLine(const string& raw) {
    string line = trim(raw);
    if (line.empty()) return nullopt;
    istringstream stream(line);
    string word;
    stream >> word;
    for (size_t index = 0; index < word.size(); index++) word[index] = static_cast<char>(toupper(word[index]));
    const vector<string>* allowed = keysFor(word);
    if (allowed == nullptr) throw LexError("CMD");
    Parsed parsed;
    parsed.command = word;
    while (stream >> word) {
        size_t equal = word.find('=');
        if (equal == string::npos) throw LexError("ARG");
        string key = word.substr(0, equal);
        string value = word.substr(equal + 1);
        for (char& ch : key) ch = static_cast<char>(tolower(ch));
        if (key.empty() || value.empty() || parsed.args.has(key)) throw LexError("ARG");
        if (find(allowed->begin(), allowed->end(), key) == allowed->end()) throw LexError("ARG");
        parsed.args.values[key] = value;
    }
    return parsed;
}

int decodeInt(const string& text) {
    if (text.empty()) throw LexError("TYPE");
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) throw LexError("TYPE");
    for (size_t index = start; index < text.size(); index++) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) throw LexError("TYPE");
    }
    return stoi(text);
}

int needInt(const Args& args, const string& key) {
    if (!args.has(key)) throw LexError("ARG");
    return decodeInt(args.at(key));
}

int needIntDefault(const Args& args, const string& key, int fallback) {
    return args.has(key) ? decodeInt(args.at(key)) : fallback;
}

string needText(const Args& args, const string& key) {
    if (!args.has(key)) throw LexError("ARG");
    string value = args.at(key);
    for (char& ch : value) ch = static_cast<char>(tolower(ch));
    return value;
}

string textOr(const Args& args, const string& key, const string& fallback) {
    return args.has(key) ? needText(args, key) : fallback;
}

string needEnum(const Args& args, const string& key, const vector<string>& allowed) {
    string value = needText(args, key);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) throw LexError("TYPE");
    return value;
}

string enumOr(const Args& args, const string& key, const vector<string>& allowed, const string& fallback) {
    string value = textOr(args, key, fallback);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) throw LexError("TYPE");
    return value;
}

void noArgs(const Args& args) {
    if (!args.values.empty()) throw LexError("ARG");
}

} // namespace engine
