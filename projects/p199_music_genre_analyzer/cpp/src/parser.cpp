#include "app.hpp"

#include <sstream>
#include <cctype>

static const char *GENRES[] = {"classical", "electronic", "jazz", "pop", "rock"};
static const char *COMMANDS[] = {"ADD", "UPDATE", "DEL", "UNDO", "PREDICT", "RANK", "STATS"};

bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens) {
    std::istringstream stream(line);
    std::string token;
    tokens.clear();
    while (stream >> token) {
        tokens.push_back(token);
    }
    return !tokens.empty();
}

bool parseIntText(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long result = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        index += 1;
    }
    value = negative ? -result : result;
    return true;
}

bool parseId(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parseIntText(text, parsed) || parsed < 1 || parsed > 999999) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseField(const std::string &text, int low, int high, int &value) {
    long long parsed = 0;
    if (!parseIntText(text, parsed) || parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseTrackArgs(const std::vector<std::string> &args, std::vector<int> &fields) {
    fields.clear();
    if (args.size() != 6) {
        return false;
    }
    int trackId = 0;
    if (!parseId(args[0], trackId)) {
        return false;
    }
    fields.push_back(trackId);
    const int lows[] = {40, 0, 0, 0, 1000};
    const int highs[] = {220, 100, 100, 100, 1200000};
    for (size_t i = 0; i < 5; i += 1) {
        int value = 0;
        if (!parseField(args[i + 1], lows[i], highs[i], value)) {
            return false;
        }
        fields.push_back(value);
    }
    return true;
}

bool parseGenre(const std::string &text, std::string &genre) {
    for (size_t i = 0; i < sizeof(GENRES) / sizeof(GENRES[0]); i += 1) {
        if (text == GENRES[i]) {
            genre = text;
            return true;
        }
    }
    return false;
}

std::string commandName(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string name = tokens[0];
    for (size_t i = 0; i < name.size(); i += 1) {
        name[i] = static_cast<char>(toupper(name[i]));
    }
    for (size_t i = 0; i < sizeof(COMMANDS) / sizeof(COMMANDS[0]); i += 1) {
        if (name == COMMANDS[i]) {
            return name;
        }
    }
    return "";
}
